//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Minimal CSS-like stylesheet parser for CustomUI.
//
//=============================================================================//

#ifndef UI_CSS_PARSER_H
#define UI_CSS_PARSER_H
#ifdef _WIN32
#pragma once
#endif

#include "ui_element.h"
#include "utlvector.h"

//-----------------------------------------------------------------------------
struct CUICSSSelector
{
	char	m_szTarget[128];
	bool	m_bIsId;
	bool	m_bIsClass;
	bool	m_bHover;
};

//-----------------------------------------------------------------------------
class CUIStyleSheet
{
public:
	bool LoadFromFile( const char *pszPath );
	bool AppendFromFile( const char *pszPath );

	void ApplyToElement( const CUIElement &element, bool bHovered, CUIStyleState &outStyle ) const;

private:
	struct CUIStyleRule
	{
		CUICSSSelector	m_Selector;
		CUIStyleState	m_Style;
	};

	bool ParseStylesheet( const char *pszText );
	bool ParseRule( const char *&pCursor, CUIStyleRule &rule );
	bool ParseSelector( const char *pszSelector, CUICSSSelector &out );
	bool ParseDeclarationBlock( const char *&pCursor, CUIStyleState &style );
	bool ParseProperty( const char *pszName, const char *pszValue, CUIStyleState &style );
	bool ParseColor( const char *pszValue, Color &color );
	bool ParseMetric( const char *pszValue, float &value, bool &bPercent );
	bool ParseTextAlign( const char *pszValue, EUITextAlign &align );

	CUtlVector<CUIStyleRule> m_Rules;
};

#endif // UI_CSS_PARSER_H
