//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_element.h"
#include "ui_css_parser.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

//-----------------------------------------------------------------------------
CUIStyleState::CUIStyleState()
{
	m_flX = 0.0f;
	m_flY = 0.0f;
	m_flWidth = 0.0f;
	m_flHeight = 0.0f;
	m_bXPercent = false;
	m_bYPercent = false;
	m_bWidthPercent = false;
	m_bHeightPercent = false;
	m_bHasPosition = false;
	m_bHasSize = false;

	m_bgColor = Color( 0, 0, 0, 0 );
	m_bHasBgColor = false;
	m_flBorderRadius = 0.0f;
	m_bHasBorderRadius = false;
	m_flOpacity = 1.0f;
	m_bHasOpacity = false;

	m_iFontSize = 16;
	m_bHasFontSize = false;
	m_textColor = Color( 255, 255, 255, 255 );
	m_bHasTextColor = false;
	m_TextAlign = UI_ALIGN_LEFT;
	m_bHasTextAlign = false;

	m_bDisplayNone = false;
	m_bHasDisplay = false;
}

//-----------------------------------------------------------------------------
void CUIStyleState::Merge( const CUIStyleState &other )
{
	if ( other.m_bHasPosition )
	{
		m_flX = other.m_flX;
		m_flY = other.m_flY;
		m_bXPercent = other.m_bXPercent;
		m_bYPercent = other.m_bYPercent;
		m_bHasPosition = true;
	}

	if ( other.m_bHasSize )
	{
		m_flWidth = other.m_flWidth;
		m_flHeight = other.m_flHeight;
		m_bWidthPercent = other.m_bWidthPercent;
		m_bHeightPercent = other.m_bHeightPercent;
		m_bHasSize = true;
	}

	if ( other.m_bHasBgColor ) { m_bgColor = other.m_bgColor; m_bHasBgColor = true; }
	if ( other.m_bHasBorderRadius ) { m_flBorderRadius = other.m_flBorderRadius; m_bHasBorderRadius = true; }
	if ( other.m_bHasOpacity ) { m_flOpacity = other.m_flOpacity; m_bHasOpacity = true; }
	if ( other.m_bHasFontSize ) { m_iFontSize = other.m_iFontSize; m_bHasFontSize = true; }
	if ( other.m_bHasTextColor ) { m_textColor = other.m_textColor; m_bHasTextColor = true; }
	if ( other.m_bHasTextAlign ) { m_TextAlign = other.m_TextAlign; m_bHasTextAlign = true; }
	if ( other.m_bHasDisplay ) { m_bDisplayNone = other.m_bDisplayNone; m_bHasDisplay = true; }
}

//-----------------------------------------------------------------------------
CUIElement::CUIElement( EUIElementType type )
{
	m_Type = type;
	m_szId[0] = 0;
	m_szClassList[0] = 0;
	m_szText[0] = 0;
	m_szCommand[0] = 0;
	m_bVisible = true;
	m_bLayoutHidden = false;
	m_bLayoutHiddenByShell = false;
	m_bHovered = false;
	m_pParent = NULL;
	m_iAbsX = 0;
	m_iAbsY = 0;
	m_iAbsW = 0;
	m_iAbsH = 0;
}

//-----------------------------------------------------------------------------
CUIElement::~CUIElement()
{
	for ( int i = 0; i < m_Children.Count(); ++i )
	{
		delete m_Children[i];
	}
	m_Children.Purge();
}

//-----------------------------------------------------------------------------
void CUIElement::SetId( const char *pszId )
{
	if ( pszId )
	{
		Q_strncpy( m_szId, pszId, sizeof( m_szId ) );
	}
	else
	{
		m_szId[0] = 0;
	}
}

//-----------------------------------------------------------------------------
void CUIElement::SetClasses( const char *pszClasses )
{
	if ( pszClasses )
	{
		Q_strncpy( m_szClassList, pszClasses, sizeof( m_szClassList ) );
	}
	else
	{
		m_szClassList[0] = 0;
	}
}

//-----------------------------------------------------------------------------
bool CUIElement::HasClass( const char *pszClass ) const
{
	if ( !pszClass || !pszClass[0] || !m_szClassList[0] )
		return false;

	const char *p = m_szClassList;
	while ( *p )
	{
		while ( *p == ' ' || *p == '\t' )
			++p;

		if ( !*p )
			break;

		const char *start = p;
		while ( *p && *p != ' ' && *p != '\t' )
			++p;

		int len = p - start;
		if ( len > 0 && !Q_strnicmp( start, pszClass, len ) && pszClass[len] == 0 )
			return true;
	}

	return false;
}

//-----------------------------------------------------------------------------
void CUIElement::SetText( const char *pszText )
{
	if ( pszText )
	{
		Q_strncpy( m_szText, pszText, sizeof( m_szText ) );
	}
	else
	{
		m_szText[0] = 0;
	}
}

//-----------------------------------------------------------------------------
void CUIElement::SetCommand( const char *pszCommand )
{
	if ( pszCommand )
	{
		Q_strncpy( m_szCommand, pszCommand, sizeof( m_szCommand ) );
	}
	else
	{
		m_szCommand[0] = 0;
	}
}

//-----------------------------------------------------------------------------
void CUIElement::SetParent( CUIElement *pParent )
{
	m_pParent = pParent;
}

//-----------------------------------------------------------------------------
CUIElement *CUIElement::AddChild( CUIElement *pChild )
{
	if ( !pChild )
		return NULL;

	pChild->SetParent( this );
	m_Children.AddToTail( pChild );
	return pChild;
}

//-----------------------------------------------------------------------------
CUIElement *CUIElement::FindById( const char *pszId )
{
	if ( !pszId || !pszId[0] )
		return NULL;

	if ( m_szId[0] && !Q_stricmp( m_szId, pszId ) )
		return this;

	for ( int i = 0; i < m_Children.Count(); ++i )
	{
		CUIElement *pFound = m_Children[i]->FindById( pszId );
		if ( pFound )
			return pFound;
	}

	return NULL;
}

//-----------------------------------------------------------------------------
void CUIElement::ApplyStyles( const CUIStyleSheet &sheet, bool bHovered )
{
	m_Style = CUIStyleState();
	sheet.ApplyToElement( *this, false, m_Style );
	if ( bHovered )
	{
		sheet.ApplyToElement( *this, true, m_Style );
	}

	if ( m_Style.m_bHasDisplay && m_Style.m_bDisplayNone )
	{
		m_bLayoutHidden = true;
	}
	else if ( !m_bLayoutHiddenByShell )
	{
		m_bLayoutHidden = false;
	}
}

//-----------------------------------------------------------------------------
void CUIElement::SetLayoutHidden( bool bHidden )
{
	m_bLayoutHiddenByShell = bHidden;
	m_bLayoutHidden = bHidden;
}

//-----------------------------------------------------------------------------
float CUIElement::ResolveMetric( float value, bool bPercent, int parentMetric )
{
	if ( bPercent )
	{
		return parentMetric * ( value * 0.01f );
	}
	return value;
}

//-----------------------------------------------------------------------------
void CUIElement::ComputeLayout( int parentX, int parentY, int parentW, int parentH )
{
	int localW = parentW;
	int localH = parentH;

	if ( m_Style.m_bHasSize )
	{
		localW = (int)ResolveMetric( m_Style.m_flWidth, m_Style.m_bWidthPercent, parentW );
		localH = (int)ResolveMetric( m_Style.m_flHeight, m_Style.m_bHeightPercent, parentH );
	}
	else if ( m_Type == UI_ELEMENT_ROOT )
	{
		localW = parentW;
		localH = parentH;
	}

	int localX = 0;
	int localY = 0;
	if ( m_Style.m_bHasPosition )
	{
		localX = (int)ResolveMetric( m_Style.m_flX, m_Style.m_bXPercent, parentW );
		localY = (int)ResolveMetric( m_Style.m_flY, m_Style.m_bYPercent, parentH );
	}

	m_iAbsX = parentX + localX;
	m_iAbsY = parentY + localY;
	m_iAbsW = MAX( localW, 0 );
	m_iAbsH = MAX( localH, 0 );

	for ( int i = 0; i < m_Children.Count(); ++i )
	{
		m_Children[i]->ComputeLayout( m_iAbsX, m_iAbsY, m_iAbsW, m_iAbsH );
	}
}

//-----------------------------------------------------------------------------
bool CUIElement::HitTest( int x, int y, CUIElement **ppHit ) const
{
	if ( !ShouldDraw() )
		return false;

	for ( int i = m_Children.Count() - 1; i >= 0; --i )
	{
		if ( m_Children[i]->HitTest( x, y, ppHit ) )
			return true;
	}

	if ( x >= m_iAbsX && y >= m_iAbsY && x < ( m_iAbsX + m_iAbsW ) && y < ( m_iAbsY + m_iAbsH ) )
	{
		if ( ppHit )
		{
			*ppHit = const_cast<CUIElement *>( this );
		}
		return true;
	}

	return false;
}
