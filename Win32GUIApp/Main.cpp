#include <Windows.h>
#include <memory>
#include "resource.h"

import Dialogs;

HINSTANCE g_hInstance;
std::unique_ptr<Dialogs::DialogBase> currentDialog = nullptr;

INT_PTR CALLBACK DialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
	UNREFERENCED_PARAMETER(nShowCmd);
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	g_hInstance = hInstance;

	PostThreadMessage(GetCurrentThreadId(), Dialogs::WM_SHOW_MY_DIALOG, (WPARAM)123, (LPARAM)456);


	Sleep(4000);

	PostThreadMessage(GetCurrentThreadId(), Dialogs::WM_SHOW_MY_LOGOUT_DIALOG, (WPARAM)123, (LPARAM)456);

	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0))
	{
		switch (msg.message)
		{
		case Dialogs::WM_SHOW_MY_DIALOG:
			if (currentDialog)
				EndDialog(currentDialog->GetDialogHWND(), 0);

			currentDialog.reset(new Dialogs::LogonDialog());
			DialogBox(g_hInstance, MAKEINTRESOURCE(IDD_FORMVIEW), NULL, DialogProc);

			
			break;
		case Dialogs::WM_SHOW_MY_LOGOUT_DIALOG:
			if (currentDialog)
				EndDialog(currentDialog->GetDialogHWND(), 0);

			currentDialog.reset(new Dialogs::LogoutDialog());
			DialogBox(g_hInstance, MAKEINTRESOURCE(IDD_LOGOUT), NULL, DialogProc);
			break;
		case WM_KEYDOWN:
			if (msg.wParam == VK_F2)
				PostThreadMessage(GetCurrentThreadId(), Dialogs::WM_SHOW_MY_LOGOUT_DIALOG, (WPARAM)123, (LPARAM)456);
			else if (msg.wParam == VK_F1)
				PostThreadMessage(GetCurrentThreadId(), Dialogs::WM_SHOW_MY_DIALOG, (WPARAM)123, (LPARAM)456);
			break;
		default:
			DispatchMessage(&msg);
			break;
		}
	}

	return (int)msg.wParam;
}

INT_PTR CALLBACK DialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) 
{
	if (currentDialog)
		return currentDialog->DialogProc(hDlg, msg, wParam, lParam);

	return DefWindowProc(hDlg, msg, wParam, lParam);
}

