module;

#include "resource.h"
#include <Windows.h>

export module Dialogs:Logon;

import :BaseC;

namespace Dialogs
{
	export class LogonDialog : public DialogBase
	{
	public:
		virtual ~LogonDialog() = default;

		INT_PTR CALLBACK DialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) override
		{
			switch (msg)
			{
			case WM_INITDIALOG:
				m_dialogHwnd = hDlg;
				SetDlgItemText(hDlg, IDC_STATIC_NAME_LABEL, L"the new text");
				return (INT_PTR)TRUE;
			case WM_ERASEBKGND:
			{
				HBITMAP hBitmap = LoadBitmap(GetModuleHandle(NULL), MAKEINTRESOURCE(IDB_MYBITMAP));
				HDC hdc = (HDC)wParam;

				// Get dialog client area dimensions
				RECT clientRect;
				GetClientRect(hDlg, &clientRect);

				// Create a compatible DC for the bitmap
				HDC hdcMem = CreateCompatibleDC(hdc);
				HGDIOBJ hOldBitmap = SelectObject(hdcMem, hBitmap);

				// Draw the bitmap
				BitBlt(hdc, 0, 0, clientRect.right, clientRect.bottom, hdcMem, 0, 0, SRCCOPY);

				// Clean up
				SelectObject(hdcMem, hOldBitmap);
				DeleteDC(hdcMem);

				return (INT_PTR)TRUE;
			}
			case WM_CTLCOLORSTATIC:
			{
				if ((HWND)lParam == GetDlgItem(hDlg, IDC_STATIC_NAME_LABEL))
				{
					SetBkMode((HDC)wParam, TRANSPARENT);
					SetTextColor((HDC)wParam, RGB(209, 205, 205));
					return (INT_PTR)GetStockObject(HOLLOW_BRUSH);
				}
				break;
			}
			case WM_CTLCOLOREDIT:
			{
				if ((HWND)lParam == GetDlgItem(hDlg, IDC_EDIT_PASSCODE))
				{
					SetBkMode((HDC)wParam, OPAQUE);
					SetBkColor((HDC)wParam, RGB(89, 86, 86));
					SetTextColor((HDC)wParam, RGB(209, 205, 205));
					return (INT_PTR)GetStockObject(HOLLOW_BRUSH);
				}
			}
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
			case WM_KEYDOWN:
				if (wParam == VK_F2)
					OutputDebugString(L"F2 hit\n");
				else if (wParam == VK_F1)
					OutputDebugString(L"F1 hit\n");
				break;
			break;
			}

			return DefWindowProc(hDlg, msg, wParam, lParam);
		}
	};
}