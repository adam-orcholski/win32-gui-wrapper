#include "thCommonDialog.h"
#include "thWindow.h"

namespace
{
    void appendDoubleNullFilter( std::vector< TCHAR> & out, const thString & name, const thString & pattern)
    {
        out.insert( out.end(), name.begin(), name.end());
        out.push_back( TEXT( '\0'));
        out.insert( out.end(), pattern.begin(), pattern.end());
        out.push_back( TEXT( '\0'));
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
    TH_ENTER_FUNCTION;
    std::vector< TCHAR> filter;

    if ( 0 == this->Filter.GetCount())
    {
        appendDoubleNullFilter( filter, TEXT( "All Files"), TEXT( "*.*"));
    }
    else
    {
        for ( int i = 0; i < this->Filter.GetCount(); i++)
        {
            appendDoubleNullFilter( filter, this->Filter[ i].Name, this->Filter[ i].Filter);
        }
    }

    filter.push_back( TEXT( '\0'));

    TH_LEAVE_FUNCTION;
    return filter;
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
