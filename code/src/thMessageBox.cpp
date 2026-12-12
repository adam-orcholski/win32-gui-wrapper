#include "thMessageBox.h"
#include "thWindow.h"

namespace
{
    UINT flagsFromButtons( thMessageBox::eButtons a_buttons)
    {
        switch ( a_buttons)
        {
        case thMessageBox::eButtons::okCancel:          return MB_OKCANCEL;
        case thMessageBox::eButtons::yesNo:             return MB_YESNO;
        case thMessageBox::eButtons::yesNoCancel:       return MB_YESNOCANCEL;
        case thMessageBox::eButtons::retryCancel:       return MB_RETRYCANCEL;
        case thMessageBox::eButtons::abortRetryIgnore:  return MB_ABORTRETRYIGNORE;
        case thMessageBox::eButtons::ok:
        default:                                        return MB_OK;
        }
    }

    thMessageBox::eResult resultFromNative( int a_id)
    {
        switch ( a_id)
        {
        case IDOK:      return thMessageBox::eResult::ok;
        case IDCANCEL:  return thMessageBox::eResult::cancel;
        case IDABORT:   return thMessageBox::eResult::abort;
        case IDRETRY:   return thMessageBox::eResult::retry;
        case IDIGNORE:  return thMessageBox::eResult::ignore;
        case IDYES:     return thMessageBox::eResult::yes;
        case IDNO:      return thMessageBox::eResult::no;
        default:        return thMessageBox::eResult::none;
        }
    }
}

thMessageBox::eResult thMessageBox::Show(
    thWindow * a_parent,
    const thString & a_text,
    const thString & a_caption,
    eButtons a_buttons)
{
    const HWND owner = a_parent ? a_parent->GetHandle() : NULL;
    const int id = MessageBox( owner, a_text.c_str(), a_caption.c_str(), flagsFromButtons( a_buttons));
    return resultFromNative( id);
}
