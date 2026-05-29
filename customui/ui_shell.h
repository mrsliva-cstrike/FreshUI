//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Multi-screen CustomUI shell (main / new game / settings / console page).
//
//=============================================================================//

#ifndef UI_SHELL_H
#define UI_SHELL_H
#ifdef _WIN32
#pragma once
#endif

#include "ui_manager.h"

//-----------------------------------------------------------------------------
enum ECustomUIScreen
{
	CUSTOMUI_SCREEN_MAIN = 0,
	CUSTOMUI_SCREEN_NEWGAME,
	CUSTOMUI_SCREEN_SETTINGS,
	CUSTOMUI_SCREEN_CONSOLE,
	CUSTOMUI_SCREEN_COUNT,
};

//-----------------------------------------------------------------------------
class CUICustomUIShell
{
public:
	CUICustomUIShell();
	~CUICustomUIShell();

	bool Init();
	void Shutdown();

	void Update( int screenW, int screenH );
	void Paint();

	bool ShouldBlockEngineInput() const;
	bool OnMouseMove( int x, int y );
	bool OnMousePressed( vgui::MouseCode code );
	bool OnMouseReleased( vgui::MouseCode code );

	CUIManager *GetActiveManager();
	ECustomUIScreen GetActiveScreen() const { return m_ActiveScreen; }

	bool HandleUIAction( const char *pszAction, CUIElement *pElement );

private:
	bool LoadScreen( ECustomUIScreen screen, const char *pszXml, const char *pszCss );
	void NavigateTo( ECustomUIScreen screen );
	void SetSettingsTab( const char *pszTabId );

	CUIManager	m_Screens[CUSTOMUI_SCREEN_COUNT];
	ECustomUIScreen m_ActiveScreen;
	char		m_szSettingsTab[32];
};

CUICustomUIShell *CustomUI_GetShell();

#endif // UI_SHELL_H
