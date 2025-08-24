module;

#include "resource.h"
#include <windows.h>

export module Dialogs:BaseC;

namespace Dialogs
{
	export class DialogBase
	{
	public:
		DialogBase() {};
		virtual ~DialogBase() = default;

		inline HWND GetDialogHWND() const { return m_dialogHwnd; }
		virtual INT_PTR CALLBACK DialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) = 0;
	protected:
		HWND m_dialogHwnd { nullptr };
	};
}