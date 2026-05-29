//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_manager.h"
#include "ui_xml_parser.h"
#include "ui_render.h"
#include "ui_shell.h"
#include "ienginevgui.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

//-----------------------------------------------------------------------------
CUIManager::CUIManager()
{
	m_pRoot = NULL;
	m_bVisible = false;
	m_iScreenW = 0;
	m_iScreenH = 0;
	m_pHovered = NULL;
	m_pPressed = NULL;
	m_pNavigationSink = NULL;
}

//-----------------------------------------------------------------------------
CUIManager::~CUIManager()
{
	Shutdown();
}

//-----------------------------------------------------------------------------
void CUIManager::Shutdown()
{
	delete m_pRoot;
	m_pRoot = NULL;
	m_pHovered = NULL;
	m_pPressed = NULL;
	m_CommandAliases.Purge();
}

//-----------------------------------------------------------------------------
bool CUIManager::Load( const char *pszXmlPath, const char *pszCssCommonPath, const char *pszCssScreenPath )
{
	Shutdown();

	if ( !m_StyleSheet.LoadFromFile( pszCssCommonPath ) )
		return false;

	if ( pszCssScreenPath && pszCssScreenPath[0] )
	{
		m_StyleSheet.AppendFromFile( pszCssScreenPath );
	}

	CUIXMLParser parser;
	if ( !parser.LoadFile( pszXmlPath, this, &m_pRoot ) )
		return false;

	RegisterCommandAlias( "GameUI_StartGame", "map d1_trainstation_01" );
	RegisterCommandAlias( "GameUI_Quit", "quit" );

	return true;
}

//-----------------------------------------------------------------------------
void CUIManager::RegisterCommandAlias( const char *pszAction, const char *pszEngineCommand )
{
	if ( !pszAction || !pszEngineCommand )
		return;

	CUICommandAlias alias;
	Q_strncpy( alias.m_szAction, pszAction, sizeof( alias.m_szAction ) );
	Q_strncpy( alias.m_szCommand, pszEngineCommand, sizeof( alias.m_szCommand ) );
	m_CommandAliases.AddToTail( alias );
}

//-----------------------------------------------------------------------------
const char *CUIManager::ResolveCommand( const char *pszCommand ) const
{
	if ( !pszCommand || !pszCommand[0] )
		return NULL;

	for ( int i = 0; i < m_CommandAliases.Count(); ++i )
	{
		if ( !Q_stricmp( m_CommandAliases[i].m_szAction, pszCommand ) )
			return m_CommandAliases[i].m_szCommand;
	}

	return pszCommand;
}

//-----------------------------------------------------------------------------
static void ApplyStylesRecursive( CUIElement *pElement, const CUIStyleSheet &sheet )
{
	if ( !pElement )
		return;

	pElement->ApplyStyles( sheet, pElement->IsHovered() );

	for ( int i = 0; i < pElement->GetChildCount(); ++i )
	{
		ApplyStylesRecursive( pElement->GetChild( i ), sheet );
	}
}

//-----------------------------------------------------------------------------
void CUIManager::Update( int screenW, int screenH )
{
	m_iScreenW = screenW;
	m_iScreenH = screenH;

	if ( !m_pRoot || !m_bVisible )
		return;

	ApplyStylesRecursive( m_pRoot, m_StyleSheet );
	m_pRoot->ComputeLayout( 0, 0, screenW, screenH );
}

//-----------------------------------------------------------------------------
void CUIManager::Paint()
{
	if ( !m_pRoot || !m_bVisible )
		return;

	UICustomRender::PaintTree( *m_pRoot );
}

//-----------------------------------------------------------------------------
bool CUIManager::OnMouseMove( int x, int y )
{
	if ( !m_pRoot || !m_bVisible )
		return false;

	CUIElement *pHit = NULL;
	m_pRoot->HitTest( x, y, &pHit );

	if ( m_pHovered != pHit )
	{
		if ( m_pHovered )
			m_pHovered->SetHovered( false );
		m_pHovered = pHit;
		if ( m_pHovered )
			m_pHovered->SetHovered( true );
	}

	return pHit != NULL;
}

//-----------------------------------------------------------------------------
void CUIManager::ExecuteElementCommand( CUIElement *pElement )
{
	if ( !pElement || !pElement->GetCommand()[0] )
		return;

	const char *pszAction = pElement->GetCommand();
	if ( m_pNavigationSink && m_pNavigationSink->HandleUIAction( pszAction, pElement ) )
		return;

	const char *pszResolved = ResolveCommand( pszAction );
	if ( !pszResolved || !pszResolved[0] )
		return;

	if ( pszResolved[0] == '#' )
	{
		// Localization token used as symbolic action name
		const char *pszToken = pszResolved + 1;
		pszResolved = ResolveCommand( pszToken );
		if ( !pszResolved )
			return;
	}

	char cmdBuffer[256];
	Q_strncpy( cmdBuffer, pszResolved, sizeof( cmdBuffer ) );

	char *pCmd = cmdBuffer;
	while ( pCmd && *pCmd )
	{
		while ( *pCmd == ' ' || *pCmd == '\t' || *pCmd == ';' )
			++pCmd;

		if ( !*pCmd )
			break;

		char *pEnd = pCmd;
		while ( *pEnd && *pEnd != ';' )
			++pEnd;

		const char saved = *pEnd;
		*pEnd = 0;
		engine->ClientCmd_Unrestricted( pCmd );
		*pEnd = saved;
		pCmd = ( saved == ';' ) ? pEnd + 1 : pEnd;
	}
}

//-----------------------------------------------------------------------------
bool CUIManager::OnMousePressed( vgui::MouseCode code )
{
	if ( code != MOUSE_LEFT || !m_pRoot || !m_bVisible )
		return false;

	m_pPressed = m_pHovered;
	return m_pPressed != NULL;
}

//-----------------------------------------------------------------------------
bool CUIManager::OnMouseReleased( vgui::MouseCode code )
{
	if ( code != MOUSE_LEFT || !m_bVisible )
		return false;

	bool bHandled = false;
	if ( m_pPressed && m_pPressed == m_pHovered )
	{
		if ( m_pPressed->GetType() == UI_ELEMENT_BUTTON )
		{
			ExecuteElementCommand( m_pPressed );
			bHandled = true;
		}
	}

	m_pPressed = NULL;
	return bHandled;
}

//-----------------------------------------------------------------------------
bool CUIManager::OnKeyCodePressed( vgui::KeyCode code )
{
	return false;
}
