//========= Copyright Valve Corporation, All rights reserved. ============//
//
// CustomUI manager: load, layout, paint, input.
//
//=============================================================================//

#ifndef UI_MANAGER_H
#define UI_MANAGER_H
#ifdef _WIN32
#pragma once
#endif

#include "ui_element.h"
#include "ui_css_parser.h"
#include <vgui/MouseCode.h>
#include <vgui/KeyCode.h>

//-----------------------------------------------------------------------------
class CUIManager
{
public:
	CUIManager();
	~CUIManager();

	bool Load( const char *pszXmlPath, const char *pszCssCommonPath, const char *pszCssScreenPath = NULL );
	void Shutdown();

	void SetNavigationSink( class CUICustomUIShell *pShell ) { m_pNavigationSink = pShell; }

	void SetVisible( bool bVisible ) { m_bVisible = bVisible; }
	bool IsVisible() const { return m_bVisible; }

	void Update( int screenW, int screenH );
	void Paint();

	bool OnMouseMove( int x, int y );
	bool OnMousePressed( vgui::MouseCode code );
	bool OnMouseReleased( vgui::MouseCode code );
	bool OnKeyCodePressed( vgui::KeyCode code );

	CUIElement *GetRoot() { return m_pRoot; }
	const CUIStyleSheet &GetStyleSheet() const { return m_StyleSheet; }

	void RegisterCommandAlias( const char *pszAction, const char *pszEngineCommand );

private:
	void ExecuteElementCommand( CUIElement *pElement );
	const char *ResolveCommand( const char *pszCommand ) const;

	CUIElement		*m_pRoot;
	CUIStyleSheet	m_StyleSheet;
	bool			m_bVisible;
	int				m_iScreenW;
	int				m_iScreenH;
	CUIElement		*m_pHovered;
	CUIElement		*m_pPressed;

	struct CUICommandAlias
	{
		char m_szAction[64];
		char m_szCommand[128];
	};
	CUtlVector<CUICommandAlias> m_CommandAliases;
	CUICustomUIShell *m_pNavigationSink;
};

#endif // UI_MANAGER_H
