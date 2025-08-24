module;

#include <Windows.h>

export module Dialogs;

export import :Logon;
export import :Logout;
export import :BaseC;

namespace Dialogs 
{
	export constexpr unsigned long WM_SHOW_MY_DIALOG = (WM_APP + 1);
	export constexpr unsigned long WM_SHOW_MY_LOGOUT_DIALOG = (WM_APP + 2);
}
