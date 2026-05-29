//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_shell.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

static CUICustomUIShell *g_pCustomUIShell = NULL;

//-----------------------------------------------------------------------------
CUICustomUIShell *CustomUI_GetShell()
{
	return g_pCustomUIShell;
}

//-----------------------------------------------------------------------------
CUICustomUIShell::CUICustomUIShell()
{
	m_ActiveScreen = CUSTOMUI_SCREEN_MAIN;
	m_szSettingsTab[0] = 0;
	Q_strncpy( m_szSettingsTab, "general", sizeof( m_szSettingsTab ) );
}

//-----------------------------------------------------------------------------
CUICustomUIShell::~CUICustomUIShell()
{
	Shutdown();
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::LoadScreen( ECustomUIScreen screen, const char *pszXml, const char *pszCss )
{
	if ( screen < 0 || screen >= CUSTOMUI_SCREEN_COUNT )
		return false;

	m_Screens[screen].SetNavigationSink( this );
	if ( !m_Screens[screen].Load( pszXml, "customui/common.css", pszCss ) )
		return false;

	m_Screens[screen].SetVisible( false );
	return true;
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::Init()
{
	if ( !LoadScreen( CUSTOMUI_SCREEN_MAIN, "customui/main_menu.xml", "customui/main_menu.css" ) )
		return false;
	if ( !LoadScreen( CUSTOMUI_SCREEN_NEWGAME, "customui/new_game.xml", "customui/new_game.css" ) )
		return false;
	if ( !LoadScreen( CUSTOMUI_SCREEN_SETTINGS, "customui/settings.xml", "customui/settings.css" ) )
		return false;
	if ( !LoadScreen( CUSTOMUI_SCREEN_CONSOLE, "customui/console_page.xml", "customui/console_page.css" ) )
		return false;

	SetSettingsTab( "general" );
	NavigateTo( CUSTOMUI_SCREEN_MAIN );
	g_pCustomUIShell = this;
	return true;
}

//-----------------------------------------------------------------------------
void CUICustomUIShell::Shutdown()
{
	for ( int i = 0; i < CUSTOMUI_SCREEN_COUNT; ++i )
	{
		m_Screens[i].Shutdown();
	}

	if ( g_pCustomUIShell == this )
	{
		g_pCustomUIShell = NULL;
	}
}

//-----------------------------------------------------------------------------
void CUICustomUIShell::NavigateTo( ECustomUIScreen screen )
{
	if ( screen < 0 || screen >= CUSTOMUI_SCREEN_COUNT )
		return;

	for ( int i = 0; i < CUSTOMUI_SCREEN_COUNT; ++i )
	{
		m_Screens[i].SetVisible( i == screen );
	}

	m_ActiveScreen = screen;

	if ( screen == CUSTOMUI_SCREEN_SETTINGS )
	{
		SetSettingsTab( m_szSettingsTab );
	}
}

//-----------------------------------------------------------------------------
void CUICustomUIShell::SetSettingsTab( const char *pszTabId )
{
	if ( !pszTabId || !pszTabId[0] )
		return;

	Q_strncpy( m_szSettingsTab, pszTabId, sizeof( m_szSettingsTab ) );

	CUIElement *pRoot = m_Screens[CUSTOMUI_SCREEN_SETTINGS].GetRoot();
	if ( !pRoot )
		return;

	static const char *s_Tabs[] = { "general", "video", "audio", "mouse", "keyboard" };
	static const char *s_ContentIds[] = { "ContentGeneral", "ContentVideo", "ContentAudio", "ContentMouse", "ContentKeyboard" };
	static const char *s_TabBtnIds[] = { "TabGeneral", "TabVideo", "TabAudio", "TabMouse", "TabKeyboard" };

	for ( int i = 0; i < ARRAYSIZE( s_Tabs ); ++i )
	{
		CUIElement *pContent = pRoot->FindById( s_ContentIds[i] );
		if ( pContent )
		{
			pContent->SetLayoutHidden( Q_stricmp( s_Tabs[i], pszTabId ) != 0 );
		}

		CUIElement *pTabBtn = pRoot->FindById( s_TabBtnIds[i] );
		if ( pTabBtn )
		{
			const bool bActive = ( Q_stricmp( s_Tabs[i], pszTabId ) == 0 );
			if ( bActive )
			{
				pTabBtn->SetClasses( "mm-tab mm-tab-active" );
			}
			else
			{
				pTabBtn->SetClasses( "mm-tab" );
			}
		}
	}
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::HandleUIAction( const char *pszAction, CUIElement *pElement )
{
	if ( !pszAction || !pszAction[0] )
		return false;

	if ( !Q_stricmp( pszAction, "nav_main" ) )
	{
		NavigateTo( CUSTOMUI_SCREEN_MAIN );
		return true;
	}
	if ( !Q_stricmp( pszAction, "nav_newgame" ) )
	{
		NavigateTo( CUSTOMUI_SCREEN_NEWGAME );
		return true;
	}
	if ( !Q_stricmp( pszAction, "nav_settings" ) )
	{
		NavigateTo( CUSTOMUI_SCREEN_SETTINGS );
		return true;
	}
	if ( !Q_stricmp( pszAction, "nav_console" ) )
	{
		NavigateTo( CUSTOMUI_SCREEN_CONSOLE );
		return true;
	}
	if ( !Q_stricmp( pszAction, "toggleconsole" ) )
	{
		engine->ClientCmd_Unrestricted( "toggleconsole" );
		return true;
	}
	if ( !Q_stricmp( pszAction, "settings_apply" ) )
	{
		engine->ClientCmd_Unrestricted( "host_writeconfig" );
		return true;
	}
	if ( !Q_strnicmp( pszAction, "tab_", 4 ) )
	{
		SetSettingsTab( pszAction + 4 );
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------
CUIManager *CUICustomUIShell::GetActiveManager()
{
	return &m_Screens[m_ActiveScreen];
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::ShouldBlockEngineInput() const
{
	if ( engine && engine->Con_IsVisible() )
		return false;

	return m_Screens[m_ActiveScreen].IsVisible();
}

//-----------------------------------------------------------------------------
void CUICustomUIShell::Update( int screenW, int screenH )
{
	CUIManager *pActive = GetActiveManager();
	if ( pActive )
	{
		pActive->Update( screenW, screenH );
	}
}

//-----------------------------------------------------------------------------
void CUICustomUIShell::Paint()
{
	CUIManager *pActive = GetActiveManager();
	if ( pActive )
	{
		pActive->Paint();
	}
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::OnMouseMove( int x, int y )
{
	if ( !ShouldBlockEngineInput() )
		return false;

	CUIManager *pActive = GetActiveManager();
	return pActive ? pActive->OnMouseMove( x, y ) : false;
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::OnMousePressed( vgui::MouseCode code )
{
	if ( !ShouldBlockEngineInput() )
		return false;

	CUIManager *pActive = GetActiveManager();
	return pActive ? pActive->OnMousePressed( code ) : false;
}

//-----------------------------------------------------------------------------
bool CUICustomUIShell::OnMouseReleased( vgui::MouseCode code )
{
	if ( !ShouldBlockEngineInput() )
		return false;

	CUIManager *pActive = GetActiveManager();
	return pActive ? pActive->OnMouseReleased( code ) : false;
}
