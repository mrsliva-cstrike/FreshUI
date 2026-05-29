//========= Copyright Valve Corporation, All rights reserved. ============//
//
// CustomUI main menu bootstrap (replaces missing Panorama main menu hooks).
//
//=============================================================================//

#ifndef CUSTOMUI_MAINMENU_H
#define CUSTOMUI_MAINMENU_H
#ifdef _WIN32
#pragma once
#endif

class CUIManager;
class CUIMenuVGuiPanel;
class CUICustomUIShell;

CUICustomUIShell *CustomUI_GetShell();

void CustomUIMainMenu_Init();
void CustomUIMainMenu_Shutdown();

CUIManager *CustomUI_GetManager();
CUIMenuVGuiPanel *CustomUI_GetMenuPanel();

void CustomUIMainMenu_SetEnabled( bool bEnabled );
bool CustomUIMainMenu_IsEnabled();

// Called from VGui_PostRender — draws above GameUI and other VGUI2 panels.
void CustomUIMainMenu_PostRender();

#endif // CUSTOMUI_MAINMENU_H
