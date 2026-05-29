//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Lightweight XML layout parser for CustomUI.
//
//=============================================================================//

#ifndef UI_XML_PARSER_H
#define UI_XML_PARSER_H
#ifdef _WIN32
#pragma once
#endif

#include "ui_element.h"

class CUIManager;

//-----------------------------------------------------------------------------
class CUIXMLParser
{
public:
	bool LoadFile( const char *pszPath, CUIManager *pManager, CUIElement **ppRoot );

private:
	const char *SkipWhitespace( const char *p );
	const char *SkipComment( const char *p );
	bool ParseElement( const char *&p, CUIElement *pParent, CUIManager *pManager );
	bool ParseAttributes( const char *&p, CUIElement *pElement );
	bool ParseAttribute( const char *&p, char *pszName, int nameLen, char *pszValue, int valueLen );
	EUIElementType TagToType( const char *pszTag ) const;
	CUIElement *CreateElementForTag( const char *pszTag ) const;
};

#endif // UI_XML_PARSER_H
