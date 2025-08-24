module;

#include "resource.h"
#include <windows.h>

export module Dialogs:Logout;

import :BaseC;

namespace Dialogs 
{
	export class LogoutDialog : public DialogBase
	{
	public:
		virtual ~LogoutDialog() = default;
		
		INT_PTR CALLBACK DialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) override
		{
			switch (msg)
			{
			case WM_INITDIALOG:
				m_dialogHwnd = hDlg;
				SetDlgItemText(hDlg, IDC_CONFIRM_LOGOUT, L"Are you sure you want to logout?");
				return (INT_PTR)TRUE;
			case WM_COMMAND:
			{
				int commandId = LOWORD(wParam);
				//int eventId = HIWORD(wParam);

				switch (commandId)
				{
				case IDOK:
				case IDCANCEL:
					EndDialog(hDlg, commandId);
					return (INT_PTR)TRUE;
				}
			}
			break;
			}

			return DefWindowProc(hDlg, msg, wParam, lParam);
		}
	};
}