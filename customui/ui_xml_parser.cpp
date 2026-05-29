//========= Copyright Valve Corporation, All rights reserved. ============//
#include "cbase.h"
#include "ui_xml_parser.h"
#include "ui_manager.h"
#include "filesystem.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

//-----------------------------------------------------------------------------
const char *CUIXMLParser::SkipWhitespace( const char *p )
{
	while ( p && ( *p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' ) )
		++p;
	return p;
}

//-----------------------------------------------------------------------------
const char *CUIXMLParser::SkipComment( const char *p )
{
	if ( p && p[0] == '<' && p[1] == '!' && p[2] == '-' && p[3] == '-' )
	{
		const char *end = V_stristr( p, "-->" );
		if ( end )
			return end + 3;
	}
	return p;
}

//-----------------------------------------------------------------------------
EUIElementType CUIXMLParser::TagToType( const char *pszTag ) const
{
	if ( !Q_stricmp( pszTag, "root" ) )
		return UI_ELEMENT_ROOT;
	if ( !Q_stricmp( pszTag, "panel" ) )
		return UI_ELEMENT_PANEL;
	if ( !Q_stricmp( pszTag, "button" ) )
		return UI_ELEMENT_BUTTON;
	if ( !Q_stricmp( pszTag, "label" ) )
		return UI_ELEMENT_LABEL;
	return UI_ELEMENT_PANEL;
}

//-----------------------------------------------------------------------------
CUIElement *CUIXMLParser::CreateElementForTag( const char *pszTag ) const
{
	return new CUIElement( TagToType( pszTag ) );
}

//-----------------------------------------------------------------------------
bool CUIXMLParser::ParseAttribute( const char *&p, char *pszName, int nameLen, char *pszValue, int valueLen )
{
	p = SkipWhitespace( p );
	if ( !*p )
		return false;

	int ni = 0;
	while ( *p && *p != '=' && *p != ' ' && *p != '\t' && *p != '/' && *p != '>' && ni < nameLen - 1 )
	{
		pszName[ni++] = *p++;
	}
	pszName[ni] = 0;

	p = SkipWhitespace( p );
	if ( *p != '=' )
		return pszName[0] != 0;

	++p;
	p = SkipWhitespace( p );

	char quote = 0;
	if ( *p == '"' || *p == '\'' )
	{
		quote = *p++;
	}

	int vi = 0;
	while ( *p && vi < valueLen - 1 )
	{
		if ( quote && *p == quote )
		{
			++p;
			break;
		}
		if ( !quote && ( *p == ' ' || *p == '\t' || *p == '/' || *p == '>' ) )
			break;

		pszValue[vi++] = *p++;
	}
	pszValue[vi] = 0;
	return true;
}

//-----------------------------------------------------------------------------
bool CUIXMLParser::ParseAttributes( const char *&p, CUIElement *pElement )
{
	while ( *p && *p != '>' && *p != '/' )
	{
		char name[64];
		char value[256];
		if ( !ParseAttribute( p, name, sizeof( name ), value, sizeof( value ) ) )
			break;

		if ( !Q_stricmp( name, "id" ) )
		{
			pElement->SetId( value );
		}
		else if ( !Q_stricmp( name, "class" ) )
		{
			pElement->SetClasses( value );
		}
		else if ( !Q_stricmp( name, "text" ) )
		{
			pElement->SetText( value );
		}
		else if ( !Q_stricmp( name, "command" ) || !Q_stricmp( name, "onclick" ) || !Q_stricmp( name, "action" ) )
		{
			pElement->SetCommand( value );
		}

		p = SkipWhitespace( p );
	}

	return true;
}

//-----------------------------------------------------------------------------
bool CUIXMLParser::ParseElement( const char *&p, CUIElement *pParent, CUIManager *pManager )
{
	p = SkipWhitespace( p );
	p = SkipComment( p );
	p = SkipWhitespace( p );

	if ( !p || *p != '<' )
		return false;

	++p;
	if ( *p == '?' )
	{
		const char *end = V_stristr( p, "?>" );
		if ( end )
		{
			p = end + 2;
			return ParseElement( p, pParent, pManager );
		}
		return false;
	}

	if ( *p == '/' )
		return false;

	char tag[64];
	int ti = 0;
	while ( *p && *p != ' ' && *p != '\t' && *p != '>' && *p != '/' && ti < (int)sizeof( tag ) - 1 )
	{
		tag[ti++] = *p++;
	}
	tag[ti] = 0;

	CUIElement *pElement = CreateElementForTag( tag );
	if ( !pElement )
		return false;

	ParseAttributes( p, pElement );

	bool bSelfClosing = false;
	p = SkipWhitespace( p );
	if ( *p == '/' )
	{
		bSelfClosing = true;
		++p;
	}
	if ( *p == '>' )
		++p;

	if ( pParent )
	{
		pParent->AddChild( pElement );
	}
	else if ( pManager )
	{
		// Root ownership handled by caller on first element
	}

	if ( !bSelfClosing )
	{
		while ( *p )
		{
			p = SkipWhitespace( p );
			p = SkipComment( p );
			p = SkipWhitespace( p );

			if ( *p == '<' && p[1] == '/' )
			{
				const char *end = V_stristr( p, ">" );
				if ( end )
					p = end + 1;
				break;
			}

			if ( *p == '<' )
			{
				if ( !ParseElement( p, pElement, pManager ) )
					break;
			}
			else
			{
				++p;
			}
		}
	}

	if ( !pParent && pManager )
	{
		// Stash root through manager load path
	}

	return true;
}

//-----------------------------------------------------------------------------
bool CUIXMLParser::LoadFile( const char *pszPath, CUIManager *pManager, CUIElement **ppRoot )
{
	if ( !pManager || !ppRoot )
		return false;

	CUtlBuffer buf( 0, 0, CUtlBuffer::TEXT_BUFFER );
	if ( !g_pFullFileSystem->ReadFile( pszPath, "GAME", buf ) )
	{
		Warning( "CustomUI: failed to load layout '%s'\n", pszPath );
		return false;
	}

	const char *p = (const char *)buf.Base();
	p = SkipWhitespace( p );

	CUIElement *pRoot = new CUIElement( UI_ELEMENT_ROOT );
	pRoot->SetId( "root" );

	while ( *p )
	{
		p = SkipWhitespace( p );
		p = SkipComment( p );
		if ( !*p )
			break;

		if ( *p == '<' && p[1] != '?' && p[1] != '!' )
		{
			if ( !ParseElement( p, pRoot, pManager ) )
				break;
		}
		else
		{
			++p;
		}
	}

	*ppRoot = pRoot;
	return true;
}
