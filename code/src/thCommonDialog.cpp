#include "thCommonDialog.h"
#include "thWindow.h"

#include <Commdlg.h>

namespace
{
    void appendDoubleNullFilter( std::vector< TCHAR> & out, const thString & name, const thString & pattern)
    {
        out.insert( out.end(), name.begin(), name.end());
        out.push_back( TEXT( '\0'));
        out.insert( out.end(), pattern.begin(), pattern.end());
        out.push_back( TEXT( '\0'));
    }

    std::vector< TCHAR> packFilterString( thDialogFilter & filter)
    {
        std::vector< TCHAR> packed;

        if ( 0 == filter.GetCount())
        {
            appendDoubleNullFilter( packed, TEXT( "All Files"), TEXT( "*.*"));
        }
        else
        {
            for ( int i = 0; i < filter.GetCount(); i++)
            {
                appendDoubleNullFilter( packed, filter[ i].Name, filter[ i].Filter);
            }
        }

        packed.push_back( TEXT( '\0'));
        return packed;
    }
}

// thCommonDialog
thCommonDialog::thCommonDialog() : m_hParent(NULL)
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

thCommonDialog::~thCommonDialog()
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

// Show Open Dialog on Window pointed by a_parentWindow.
// if a_parentWindow == 0, dialog has no parent.
// return non-zero value when successfull
bool_t thCommonDialog::Show(thWindow * const a_parentWindow)
{
    bool_t fResult = false;

    if (a_parentWindow) {
        this->m_hParent = a_parentWindow->GetHandle();
    }
    else {
        this->m_hParent = NULL;
    }

    fResult = this->show();

    return fResult;
}

thOpenDialog::thOpenDialog()
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

thOpenDialog::~thOpenDialog()
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

std::vector< TCHAR> thOpenDialog::getFilterString()
{
    return packFilterString( this->Filter);
}

std::vector< TCHAR> thSaveDialog::getFilterString()
{
    return packFilterString( this->Filter);
}

thSaveDialog::thSaveDialog()
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

thSaveDialog::~thSaveDialog()
{
    TH_ENTER_FUNCTION;
    TH_LEAVE_FUNCTION;
}

bool_t thSaveDialog::show()
{
    TH_ENTER_FUNCTION;
    bool_t fResult = FALSE;
    std::vector< TCHAR> filter = getFilterString();

    OPENFILENAME     ofn = { 0 };
    TCHAR            szFileName[ MAX_PATH] = TEXT( "");

    if ( false == this->FileName.empty())
    {
        _tcscpy_s( szFileName, this->FileName.c_str());
    }

    ofn.lStructSize =       sizeof( ofn);
    ofn.hwndOwner =         this->m_hParent;
    ofn.lpstrFile =         szFileName;
    ofn.nMaxFile =          MAX_PATH;
    ofn.lpstrFilter =       filter.data();
    ofn.nFilterIndex =      1;
    ofn.lpstrFileTitle =    NULL;
    ofn.nMaxFileTitle =     0;
    ofn.lpstrInitialDir =   NULL;
    ofn.Flags =             OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY;

    if ( GetSaveFileName( &ofn))
    {
        this->FileName = szFileName;
        fResult = TRUE;
    }
    else
    {
        const DWORD dlgError = CommDlgExtendedError();

        if ( 0 != dlgError)
        {
            MSG_WARNING( TEXT( "GetSaveFileName failed. CommDlgExtendedError = 0x%X"), dlgError);
        }
    }

    TH_LEAVE_FUNCTION;
    return fResult;
}

void thFontDialog::ApplyTo( thWindow * a_window)
{
    if ( nullptr == a_window)
    {
        return;
    }

    if ( false == this->FaceName.empty())
    {
        a_window->Font.SetName( this->FaceName);
    }

    if ( this->Size > 0)
    {
        a_window->Font.SetSize( static_cast< uint32_t>( this->Size));
    }
}

bool_t thFontDialog::show()
{
    TH_ENTER_FUNCTION;
    bool_t fResult = FALSE;
    LOGFONT logFont = { 0 };

    if ( false == this->FaceName.empty())
    {
        _tcscpy_s( logFont.lfFaceName, this->FaceName.c_str());
    }

    HDC hdc = GetDC( this->m_hParent);

    if ( this->Size > 0)
    {
        logFont.lfHeight = -MulDiv( this->Size, GetDeviceCaps( hdc, LOGPIXELSY), 72);
    }

    ReleaseDC( this->m_hParent, hdc);

    CHOOSEFONT choose = { 0 };
    choose.lStructSize = sizeof( choose);
    choose.hwndOwner = this->m_hParent;
    choose.lpLogFont = &logFont;
    choose.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_EFFECTS;
    choose.rgbColors = this->Color.Native();

    if ( ChooseFont( &choose))
    {
        this->FaceName = logFont.lfFaceName;
        this->Color = thColor( choose.rgbColors);

        hdc = GetDC( this->m_hParent);
        const int logPixels = GetDeviceCaps( hdc, LOGPIXELSY);
        ReleaseDC( this->m_hParent, hdc);

        if ( logFont.lfHeight < 0 && logPixels)
        {
            this->Size = MulDiv( -logFont.lfHeight, 72, logPixels);
        }

        fResult = TRUE;
    }

    TH_LEAVE_FUNCTION;
    return fResult;
}

bool_t thColorDialog::show()
{
    TH_ENTER_FUNCTION;
    bool_t fResult = FALSE;
    static COLORREF customColors[ 16] = { 0 };

    CHOOSECOLOR choose = { 0 };
    choose.lStructSize = sizeof( choose);
    choose.hwndOwner = this->m_hParent;
    choose.rgbResult = this->Color.Native();
    choose.lpCustColors = customColors;
    choose.Flags = CC_RGBINIT | CC_FULLOPEN;

    if ( ChooseColor( &choose))
    {
        this->Color = thColor( choose.rgbResult);
        fResult = TRUE;
    }

    TH_LEAVE_FUNCTION;
    return fResult;
}

bool_t thOpenDialog::show()
{
    TH_ENTER_FUNCTION;
    bool_t fResult = FALSE;
    std::vector< TCHAR> filter = getFilterString();

    OPENFILENAME     ofn = { 0 };
    TCHAR            szFileName[ MAX_PATH] = TEXT( "");

    ofn.lStructSize =       sizeof( ofn);
    ofn.hwndOwner =         this->m_hParent;
    ofn.lpstrFile =         szFileName;
    ofn.lpstrFile[ 0] =     TEXT( '\0');
    ofn.nMaxFile =          MAX_PATH;
    ofn.lpstrFilter =       filter.data();
    ofn.nFilterIndex =      1;
    ofn.lpstrFileTitle =    NULL;
    ofn.nMaxFileTitle =     0;
    ofn.lpstrInitialDir =   NULL;
    ofn.Flags =             OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if ( GetOpenFileName( &ofn))
    {
        this->FileName = szFileName;
        fResult = TRUE;
    }
    else
    {
        this->FileName.clear();
        const DWORD dlgError = CommDlgExtendedError();

        if ( 0 != dlgError)
        {
            MSG_WARNING( TEXT( "GetOpenFileName failed. CommDlgExtendedError = 0x%X"), dlgError);
        }
    }

    TH_LEAVE_FUNCTION;
    return fResult;
}
