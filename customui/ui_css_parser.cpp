//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_css_parser.h"
#include "filesystem.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

//-----------------------------------------------------------------------------
static void UI_StripTrailingWhitespace( char *psz )
{
	if ( !psz )
		return;

	int len = Q_strlen( psz );
	while ( len > 0 && ( psz[len - 1] == ' ' || psz[len - 1] == '\t' || psz[len - 1] == '\n' || psz[len - 1] == '\r' ) )
	{
		psz[--len] = 0;
	}
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::LoadFromFile( const char *pszPath )
{
	m_Rules.Purge();

	CUtlBuffer buf( 0, 0, CUtlBuffer::TEXT_BUFFER );
	if ( !g_pFullFileSystem->ReadFile( pszPath, "GAME", buf ) )
	{
		Warning( "CustomUI: failed to load stylesheet '%s'\n", pszPath );
		return false;
	}

	return ParseStylesheet( (const char *)buf.Base() );
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::AppendFromFile( const char *pszPath )
{
	CUtlBuffer buf( 0, 0, CUtlBuffer::TEXT_BUFFER );
	if ( !g_pFullFileSystem->ReadFile( pszPath, "GAME", buf ) )
	{
		Warning( "CustomUI: failed to append stylesheet '%s'\n", pszPath );
		return false;
	}

	return ParseStylesheet( (const char *)buf.Base() );
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseColor( const char *pszValue, Color &color )
{
	if ( !pszValue )
		return false;

	if ( Q_strnicmp( pszValue, "rgba(", 5 ) == 0 )
	{
		int r = 255, g = 255, b = 255, a = 255;
		sscanf( pszValue + 5, "%d,%d,%d,%d", &r, &g, &b, &a );
		color.SetColor( r, g, b, a );
		return true;
	}

	if ( pszValue[0] == '#' && Q_strlen( pszValue ) >= 7 )
	{
		int r = 0, g = 0, b = 0;
		sscanf( pszValue + 1, "%02x%02x%02x", &r, &g, &b );
		color.SetColor( r, g, b, 255 );
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseMetric( const char *pszValue, float &value, bool &bPercent )
{
	if ( !pszValue || !pszValue[0] )
		return false;

	bPercent = ( strchr( pszValue, '%' ) != NULL );
	value = (float)atof( pszValue );
	return true;
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseTextAlign( const char *pszValue, EUITextAlign &align )
{
	if ( !Q_stricmp( pszValue, "center" ) )
	{
		align = UI_ALIGN_CENTER;
		return true;
	}
	if ( !Q_stricmp( pszValue, "right" ) )
	{
		align = UI_ALIGN_RIGHT;
		return true;
	}
	align = UI_ALIGN_LEFT;
	return true;
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseProperty( const char *pszName, const char *pszValue, CUIStyleState &style )
{
	if ( !Q_stricmp( pszName, "x" ) )
	{
		style.m_bHasPosition = true;
		return ParseMetric( pszValue, style.m_flX, style.m_bXPercent );
	}
	if ( !Q_stricmp( pszName, "y" ) )
	{
		style.m_bHasPosition = true;
		return ParseMetric( pszValue, style.m_flY, style.m_bYPercent );
	}
	if ( !Q_stricmp( pszName, "width" ) )
	{
		style.m_bHasSize = true;
		return ParseMetric( pszValue, style.m_flWidth, style.m_bWidthPercent );
	}
	if ( !Q_stricmp( pszName, "height" ) )
	{
		style.m_bHasSize = true;
		return ParseMetric( pszValue, style.m_flHeight, style.m_bHeightPercent );
	}
	if ( !Q_stricmp( pszName, "background-color" ) )
	{
		style.m_bHasBgColor = ParseColor( pszValue, style.m_bgColor );
		return style.m_bHasBgColor;
	}
	if ( !Q_stricmp( pszName, "border-radius" ) )
	{
		style.m_flBorderRadius = (float)atof( pszValue );
		style.m_bHasBorderRadius = true;
		return true;
	}
	if ( !Q_stricmp( pszName, "opacity" ) )
	{
		style.m_flOpacity = (float)atof( pszValue );
		style.m_bHasOpacity = true;
		return true;
	}
	if ( !Q_stricmp( pszName, "font-size" ) )
	{
		style.m_iFontSize = (int)atoi( pszValue );
		style.m_bHasFontSize = true;
		return true;
	}
	if ( !Q_stricmp( pszName, "color" ) )
	{
		style.m_bHasTextColor = ParseColor( pszValue, style.m_textColor );
		return style.m_bHasTextColor;
	}
	if ( !Q_stricmp( pszName, "text-align" ) )
	{
		style.m_bHasTextAlign = ParseTextAlign( pszValue, style.m_TextAlign );
		return style.m_bHasTextAlign;
	}
	if ( !Q_stricmp( pszName, "display" ) && !Q_stricmp( pszValue, "none" ) )
	{
		style.m_bDisplayNone = true;
		style.m_bHasDisplay = true;
		return true;
	}

	return false;
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseDeclarationBlock( const char *&pCursor, CUIStyleState &style )
{
	while ( *pCursor )
	{
		while ( *pCursor && ( *pCursor == ' ' || *pCursor == '\t' || *pCursor == '\n' || *pCursor == '\r' ) )
			++pCursor;

		if ( *pCursor == '}' || !*pCursor )
			break;

		char name[64];
		char value[128];
		int ni = 0;
		while ( *pCursor && *pCursor != ':' && *pCursor != ' ' && *pCursor != '\t' && ni < (int)sizeof( name ) - 1 )
		{
			name[ni++] = *pCursor++;
		}
		name[ni] = 0;

		while ( *pCursor == ':' || *pCursor == ' ' || *pCursor == '\t' )
			++pCursor;

		int vi = 0;
		while ( *pCursor && *pCursor != ';' && *pCursor != '}' && vi < (int)sizeof( value ) - 1 )
		{
			value[vi++] = *pCursor++;
		}
		value[vi] = 0;

		while ( vi > 0 && ( value[vi - 1] == ' ' || value[vi - 1] == '\t' ) )
			value[--vi] = 0;

		if ( name[0] )
		{
			ParseProperty( name, value, style );
		}

		if ( *pCursor == ';' )
			++pCursor;
	}

	if ( *pCursor == '}' )
		++pCursor;

	return true;
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseSelector( const char *pszSelector, CUICSSSelector &out )
{
	Q_strncpy( out.m_szTarget, pszSelector, sizeof( out.m_szTarget ) );
	out.m_bIsId = false;
	out.m_bIsClass = false;
	out.m_bHover = false;

	char *hover = V_stristr( out.m_szTarget, ":hover" );
	if ( hover )
	{
		out.m_bHover = true;
		*hover = 0;
		UI_StripTrailingWhitespace( out.m_szTarget );
	}

	UI_StripTrailingWhitespace( out.m_szTarget );
	if ( out.m_szTarget[0] == '#' )
	{
		out.m_bIsId = true;
		Q_memmove( out.m_szTarget, out.m_szTarget + 1, Q_strlen( out.m_szTarget ) );
	}
	else if ( out.m_szTarget[0] == '.' )
	{
		out.m_bIsClass = true;
		Q_memmove( out.m_szTarget, out.m_szTarget + 1, Q_strlen( out.m_szTarget ) );
	}

	return out.m_szTarget[0] != 0;
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseRule( const char *&pCursor, CUIStyleRule &rule )
{
	while ( *pCursor && ( *pCursor == ' ' || *pCursor == '\t' || *pCursor == '\n' || *pCursor == '\r' ) )
		++pCursor;

	if ( !*pCursor || *pCursor == '}' )
		return false;

	char selector[128];
	int si = 0;
	while ( *pCursor && *pCursor != '{' && si < (int)sizeof( selector ) - 1 )
	{
		selector[si++] = *pCursor++;
	}
	selector[si] = 0;
	UI_StripTrailingWhitespace( selector );

	while ( *pCursor && *pCursor != '{' )
		++pCursor;
	if ( *pCursor == '{' )
		++pCursor;

	if ( !ParseSelector( selector, rule.m_Selector ) )
		return false;

	rule.m_Style = CUIStyleState();
	return ParseDeclarationBlock( pCursor, rule.m_Style );
}

//-----------------------------------------------------------------------------
bool CUIStyleSheet::ParseStylesheet( const char *pszText )
{
	if ( !pszText )
		return false;

	char *mutableText = new char[Q_strlen( pszText ) + 1];
	Q_strcpy( mutableText, pszText );

	for ( char *p = mutableText; *p; ++p )
	{
		if ( p[0] == '/' && p[1] == '*' )
		{
			char *end = V_stristr( p + 2, "*/" );
			if ( end )
			{
				Q_memset( p, ' ', end + 2 - p );
				p = end + 1;
			}
		}
	}

	const char *pCursor = mutableText;
	while ( *pCursor )
	{
		CUIStyleRule rule;
		const char *before = pCursor;
		if ( !ParseRule( pCursor, rule ) )
		{
			if ( pCursor == before )
				++pCursor;
			if ( !*pCursor )
				break;
			continue;
		}
		m_Rules.AddToTail( rule );
	}

	delete [] mutableText;
	return m_Rules.Count() > 0;
}

//-----------------------------------------------------------------------------
void CUIStyleSheet::ApplyToElement( const CUIElement &element, bool bHovered, CUIStyleState &outStyle ) const
{
	for ( int i = 0; i < m_Rules.Count(); ++i )
	{
		const CUIStyleRule &rule = m_Rules[i];
		if ( rule.m_Selector.m_bHover != bHovered )
			continue;

		bool match = false;
		if ( rule.m_Selector.m_bIsId && element.GetId()[0] && !Q_stricmp( rule.m_Selector.m_szTarget, element.GetId() ) )
		{
			match = true;
		}
		else if ( rule.m_Selector.m_bIsClass && element.HasClass( rule.m_Selector.m_szTarget ) )
		{
			match = true;
		}

		if ( match )
		{
			outStyle.Merge( rule.m_Style );
		}
	}
}
