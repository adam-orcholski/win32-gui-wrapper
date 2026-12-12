#include "thWin32App.h"

#include <algorithm>
#include <cwctype>
#include <vector>

#pragma comment( linker, "/manifestdependency:\"type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' \
language='*'\"")

class NotepadApp;

class NotepadWindow
{
public:
    explicit NotepadWindow( NotepadApp & a_app);

    NotepadApp &                    m_app;

    std::unique_ptr< thForm>        m_form;
    std::unique_ptr< thMenu>        m_mainMenu;
    std::unique_ptr< thMenu>        m_fileMenu;
    std::unique_ptr< thMenu>        m_editMenu;
    std::unique_ptr< thImageList>   m_toolbarImages;
    std::unique_ptr< thToolbar>     m_toolbar;
    std::unique_ptr< thRichEdit>    m_editor;
    std::unique_ptr< thStatusBar>   m_status;

    std::unique_ptr< thForm>        m_optionsForm;
    std::unique_ptr< thGroupBox>    m_syntaxGroup;
    std::unique_ptr< thRadioButton> m_radioNone;
    std::unique_ptr< thRadioButton> m_radioCpp;
    std::unique_ptr< thButton>      m_applyButton;

    thString                        m_filePath;

    void                updateCaption();

private:
    void                addFileFilters( thDialogFilter & a_filter);
    void                addToolbarButton( const thString & a_text, int a_image, thEventCallbackFunc_t a_fn);
    void                createToolbar();
    void                updateStatus();
    void                applyLexer( thRichEdit::eLexer a_lexer);
    void                syncOptionsRadios();
    thRichEdit::eLexer  lexerFromPath( const thString & a_path) const;
    bool                promptToSave();
    bool                writePath( const thString & a_path);
    bool                loadPath( const thString & a_path);
    bool                save( bool a_saveAs);

    thResult_t          Form_onClose( thObject *, thEventParams_t);
    thResult_t          Form_onDestroy( thObject *, thEventParams_t);
    thResult_t          FileNew_onClick( thObject *, thEventParams_t);
    thResult_t          FileOpen_onClick( thObject *, thEventParams_t);
    thResult_t          FileSave_onClick( thObject *, thEventParams_t);
    thResult_t          FileSaveAs_onClick( thObject *, thEventParams_t);
    thResult_t          FileExit_onClick( thObject *, thEventParams_t);
    thResult_t          EditUndo_onClick( thObject *, thEventParams_t);
    thResult_t          EditRedo_onClick( thObject *, thEventParams_t);
    thResult_t          EditCut_onClick( thObject *, thEventParams_t);
    thResult_t          EditCopy_onClick( thObject *, thEventParams_t);
    thResult_t          EditPaste_onClick( thObject *, thEventParams_t);
    thResult_t          EditSelectAll_onClick( thObject *, thEventParams_t);
    thResult_t          Options_onClick( thObject *, thEventParams_t);
    thResult_t          OptionsClose_onClick( thObject *, thEventParams_t);
    thResult_t          OptionsApply_onClick( thObject *, thEventParams_t);
};

class NotepadApp : public thWin32App
{
public:
    NotepadApp();

    std::unique_ptr< NotepadWindow> m_window;
};

static void bindClick( thMenuItem * a_item, thEventCallbackFunc_t a_fn)
{
    if ( a_item)
    {
        a_item->OnClick = a_fn;
    }
}

static HBITMAP makeGlyphBitmap( const wchar_t * a_glyph)
{
    const int cx = 16;
    const int cy = 16;
    const COLORREF mask = RGB( 255, 0, 255);

    HDC screen = GetDC( NULL);
    HDC mem = CreateCompatibleDC( screen);
    HBITMAP bmp = CreateCompatibleBitmap( screen, cx, cy);
    HGDIOBJ oldBmp = SelectObject( mem, bmp);

    RECT rc{ 0, 0, cx, cy };
    HBRUSH brush = CreateSolidBrush( mask);
    FillRect( mem, &rc, brush);
    DeleteObject( brush);

    HFONT font = CreateFont(
        16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
        NONANTIALIASED_QUALITY, DEFAULT_PITCH,
        TEXT( "Segoe MDL2 Assets"));
    HGDIOBJ oldFont = SelectObject( mem, font);
    SetBkMode( mem, TRANSPARENT);
    SetTextColor( mem, RGB( 32, 32, 32));
    DrawText( mem, a_glyph, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject( mem, oldFont);
    DeleteObject( font);
    SelectObject( mem, oldBmp);
    DeleteDC( mem);
    ReleaseDC( NULL, screen);
    return bmp;
}

static int addGlyph( thImageList & a_list, const wchar_t * a_glyph)
{
    HBITMAP bmp = makeGlyphBitmap( a_glyph);
    const int index = a_list.AddBitmap( bmp, RGB( 255, 0, 255));
    DeleteObject( bmp);
    return index;
}

static thString lowerCopy( thString a_text)
{
    std::transform( a_text.begin(), a_text.end(), a_text.begin(),
        []( wchar_t ch) { return static_cast< wchar_t>( towlower( ch)); });
    return a_text;
}

static std::string bytesToUtf8( const uint8_t * a_data, size_t a_size)
{
    if (( a_size >= 3) && ( 0xEF == a_data[ 0]) && ( 0xBB == a_data[ 1]) && ( 0xBF == a_data[ 2]))
    {
        return std::string( reinterpret_cast< const char *>( a_data + 3), a_size - 3);
    }

    if (( a_size >= 2) && ( 0xFF == a_data[ 0]) && ( 0xFE == a_data[ 1]))
    {
        const wchar_t * wide = reinterpret_cast< const wchar_t *>( a_data + 2);
        const size_t count = ( a_size - 2) / sizeof( wchar_t);
        return WStringToString( std::wstring( wide, count));
    }

    std::string raw( reinterpret_cast< const char *>( a_data), a_size);
    for ( char & ch : raw)
    {
        if ( '\0' == ch)
        {
            ch = ' ';
        }
    }
    return raw;
}

NotepadApp::NotepadApp()
{
    m_window = std::make_unique< NotepadWindow>( *this);
    OnIdle = [ this]()
    {
        if ( m_window)
        {
            m_window->updateCaption();
        }
        return 0;
    };
    m_window->m_form->Show();
}

#if TH_DEBUG_LEVEL == 0
int WinMain( _In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
#else
int main()
#endif
{
    NotepadApp app;
    return app.Run();
}

NotepadWindow::NotepadWindow( NotepadApp & a_app)
    :
    m_app( a_app)
{
    m_fileMenu = std::make_unique< thMenu>();
    m_fileMenu->Items.Add( TEXT( "&New\tCtrl+N"));
    m_fileMenu->Items.Add( TEXT( "&Open...\tCtrl+O"));
    m_fileMenu->Items.Add( TEXT( "&Save\tCtrl+S"));
    m_fileMenu->Items.Add( TEXT( "Save &As..."));
    m_fileMenu->Items.Add( TEXT( "-"));
    m_fileMenu->Items.Add( TEXT( "E&xit"));

    m_editMenu = std::make_unique< thMenu>();
    m_editMenu->Items.Add( TEXT( "&Undo\tCtrl+Z"));
    m_editMenu->Items.Add( TEXT( "&Redo\tCtrl+Y"));
    m_editMenu->Items.Add( TEXT( "-"));
    m_editMenu->Items.Add( TEXT( "Cu&t\tCtrl+X"));
    m_editMenu->Items.Add( TEXT( "&Copy\tCtrl+C"));
    m_editMenu->Items.Add( TEXT( "&Paste\tCtrl+V"));
    m_editMenu->Items.Add( TEXT( "-"));
    m_editMenu->Items.Add( TEXT( "Select &All\tCtrl+A"));

    m_mainMenu = std::make_unique< thMenu>();
    m_mainMenu->Items.Add( TEXT( "&File"));
    m_mainMenu->Items[ 0]->SubMenu = m_fileMenu.get();
    m_mainMenu->Items.Add( TEXT( "&Edit"));
    m_mainMenu->Items[ 1]->SubMenu = m_editMenu.get();
    m_mainMenu->Items.Add( TEXT( "&Options"));

    bindClick( m_fileMenu->Items[ 0], std::bind( &NotepadWindow::FileNew_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_fileMenu->Items[ 1], std::bind( &NotepadWindow::FileOpen_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_fileMenu->Items[ 2], std::bind( &NotepadWindow::FileSave_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_fileMenu->Items[ 3], std::bind( &NotepadWindow::FileSaveAs_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_fileMenu->Items[ 5], std::bind( &NotepadWindow::FileExit_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_editMenu->Items[ 0], std::bind( &NotepadWindow::EditUndo_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_editMenu->Items[ 1], std::bind( &NotepadWindow::EditRedo_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_editMenu->Items[ 3], std::bind( &NotepadWindow::EditCut_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_editMenu->Items[ 4], std::bind( &NotepadWindow::EditCopy_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_editMenu->Items[ 5], std::bind( &NotepadWindow::EditPaste_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_editMenu->Items[ 7], std::bind( &NotepadWindow::EditSelectAll_onClick, this, std::placeholders::_1, std::placeholders::_2));
    bindClick( m_mainMenu->Items[ 2], std::bind( &NotepadWindow::Options_onClick, this, std::placeholders::_1, std::placeholders::_2));

    m_form = std::make_unique< thForm>();
    m_form->Width = 900;
    m_form->Height = 640;
    m_form->X = 80;
    m_form->Y = 60;
    m_form->Text = TEXT( "Notepad");
    m_form->SetMenu( m_mainMenu.get());
    m_form->OnClose = std::bind( &NotepadWindow::Form_onClose, this, std::placeholders::_1, std::placeholders::_2);
    m_form->OnDestroy = std::bind( &NotepadWindow::Form_onDestroy, this, std::placeholders::_1, std::placeholders::_2);

    ACCEL accels[ 10]{};
    accels[ 0] = { FVIRTKEY | FCONTROL, 'N', static_cast< WORD>( GetMenuItemID( m_fileMenu->m_hMenuHandle, 0)) };
    accels[ 1] = { FVIRTKEY | FCONTROL, 'O', static_cast< WORD>( GetMenuItemID( m_fileMenu->m_hMenuHandle, 1)) };
    accels[ 2] = { FVIRTKEY | FCONTROL, 'S', static_cast< WORD>( GetMenuItemID( m_fileMenu->m_hMenuHandle, 2)) };
    accels[ 3] = { FVIRTKEY | FCONTROL, 'Z', static_cast< WORD>( GetMenuItemID( m_editMenu->m_hMenuHandle, 0)) };
    accels[ 4] = { FVIRTKEY | FCONTROL, 'Y', static_cast< WORD>( GetMenuItemID( m_editMenu->m_hMenuHandle, 1)) };
    accels[ 5] = { FVIRTKEY | FCONTROL, 'X', static_cast< WORD>( GetMenuItemID( m_editMenu->m_hMenuHandle, 3)) };
    accels[ 6] = { FVIRTKEY | FCONTROL, 'C', static_cast< WORD>( GetMenuItemID( m_editMenu->m_hMenuHandle, 4)) };
    accels[ 7] = { FVIRTKEY | FCONTROL, 'V', static_cast< WORD>( GetMenuItemID( m_editMenu->m_hMenuHandle, 5)) };
    accels[ 8] = { FVIRTKEY | FCONTROL, 'A', static_cast< WORD>( GetMenuItemID( m_editMenu->m_hMenuHandle, 7)) };
    accels[ 9] = { FVIRTKEY | FCONTROL | FSHIFT, 'S', static_cast< WORD>( GetMenuItemID( m_fileMenu->m_hMenuHandle, 3)) };
    m_app.Accelerators = thAcceleratorTable( accels, 10);

    m_status = std::make_unique< thStatusBar>( m_form.get());
    m_status->SetParts( { 520, -1 });

    createToolbar();

    const int toolbar_h = static_cast< int>( m_toolbar->Height);
    const int status_h = static_cast< int>( m_status->Height);
    const int editor_y = ( toolbar_h > 0) ? toolbar_h : 28;
    const int editor_h = static_cast< int>( m_form->Height) - editor_y - (( status_h > 0) ? status_h : 0);

    m_editor = std::make_unique< thRichEdit>( m_form.get(), 0, editor_y);
    m_editor->Width = m_form->Width;
    m_editor->Height = ( editor_h > 0) ? editor_h : m_form->Height;
    m_editor->Anchors.Right = true;
    m_editor->Anchors.Bottom = true;
    m_editor->SetLexer( thRichEdit::eLexer::none);

    m_optionsForm = std::make_unique< thForm>();
    m_optionsForm->Width = 320;
    m_optionsForm->Height = 220;
    m_optionsForm->Text = TEXT( "Options");
    m_optionsForm->Resizable = false;
    m_optionsForm->OnClose = std::bind( &NotepadWindow::OptionsClose_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_syntaxGroup = std::make_unique< thGroupBox>( m_optionsForm.get(), 12, 12);
    m_syntaxGroup->Width = 290;
    m_syntaxGroup->Height = 110;
    m_syntaxGroup->Text = TEXT( "Syntax coloring");

    m_radioNone = std::make_unique< thRadioButton>( m_optionsForm.get(), 28, 40);
    m_radioNone->Text = TEXT( "None");
    m_radioNone->Width = 240;
    SetWindowLongPtr( m_radioNone->GetHandle(), GWL_STYLE,
        GetWindowLongPtr( m_radioNone->GetHandle(), GWL_STYLE) | WS_GROUP);
    m_radioNone->SetChecked( true);

    m_radioCpp = std::make_unique< thRadioButton>( m_optionsForm.get(), 28, 72);
    m_radioCpp->Text = TEXT( "C / C++  (.c .cpp .h .hpp)");
    m_radioCpp->Width = 260;

    m_applyButton = std::make_unique< thButton>( m_optionsForm.get(), 28, 140);
    m_applyButton->Text = TEXT( "Apply");
    m_applyButton->Width = 90;
    m_applyButton->OnClick = std::bind( &NotepadWindow::OptionsApply_onClick, this, std::placeholders::_1, std::placeholders::_2);

    applyLexer( thRichEdit::eLexer::none);
    m_editor->EmptyUndoBuffer();
    m_editor->SetSavePoint();
    updateCaption();
    updateStatus();
}

void NotepadWindow::addFileFilters( thDialogFilter & a_filter)
{
    thDialogFilterItem text( TEXT( "Text"), TEXT( "*.txt"));
    thDialogFilterItem cpp( TEXT( "C/C++"), TEXT( "*.c;*.cpp;*.h;*.hpp"));
    thDialogFilterItem all( TEXT( "All"), TEXT( "*.*"));
    a_filter.Add( text);
    a_filter.Add( cpp);
    a_filter.Add( all);
}

void NotepadWindow::addToolbarButton( const thString & a_text, int a_image, thEventCallbackFunc_t a_fn)
{
    m_toolbar->Items.Add( a_text);
    thToolbarItem * item = m_toolbar->Items[ static_cast< uint32_t>( m_toolbar->Items.Size() - 1)];
    if ( item)
    {
        item->SetImageIndex( a_image);
        item->OnClick = a_fn;
    }
}

void NotepadWindow::createToolbar()
{
    m_toolbarImages = std::make_unique< thImageList>( 16, 16);

    const int imgNew     = addGlyph( *m_toolbarImages, L"\uE8A5");
    const int imgOpen    = addGlyph( *m_toolbarImages, L"\uE8E5");
    const int imgSave    = addGlyph( *m_toolbarImages, L"\uE74E");
    const int imgCut     = addGlyph( *m_toolbarImages, L"\uE8C6");
    const int imgCopy    = addGlyph( *m_toolbarImages, L"\uE8C8");
    const int imgPaste   = addGlyph( *m_toolbarImages, L"\uE77F");
    const int imgUndo    = addGlyph( *m_toolbarImages, L"\uE7A7");
    const int imgRedo    = addGlyph( *m_toolbarImages, L"\uE7A6");
    const int imgOptions = addGlyph( *m_toolbarImages, L"\uE713");

    m_toolbar = std::make_unique< thToolbar>( m_form.get());
    m_toolbar->SetImageList( m_toolbarImages.get());

    addToolbarButton( TEXT( "New"),     imgNew,     std::bind( &NotepadWindow::FileNew_onClick, this, std::placeholders::_1, std::placeholders::_2));
    addToolbarButton( TEXT( "Open"),    imgOpen,    std::bind( &NotepadWindow::FileOpen_onClick, this, std::placeholders::_1, std::placeholders::_2));
    addToolbarButton( TEXT( "Save"),    imgSave,    std::bind( &NotepadWindow::FileSave_onClick, this, std::placeholders::_1, std::placeholders::_2));
    m_toolbar->Items.Add( TEXT( "-"));
    addToolbarButton( TEXT( "Cut"),     imgCut,     std::bind( &NotepadWindow::EditCut_onClick, this, std::placeholders::_1, std::placeholders::_2));
    addToolbarButton( TEXT( "Copy"),    imgCopy,    std::bind( &NotepadWindow::EditCopy_onClick, this, std::placeholders::_1, std::placeholders::_2));
    addToolbarButton( TEXT( "Paste"),   imgPaste,   std::bind( &NotepadWindow::EditPaste_onClick, this, std::placeholders::_1, std::placeholders::_2));
    m_toolbar->Items.Add( TEXT( "-"));
    addToolbarButton( TEXT( "Undo"),    imgUndo,    std::bind( &NotepadWindow::EditUndo_onClick, this, std::placeholders::_1, std::placeholders::_2));
    addToolbarButton( TEXT( "Redo"),    imgRedo,    std::bind( &NotepadWindow::EditRedo_onClick, this, std::placeholders::_1, std::placeholders::_2));
    m_toolbar->Items.Add( TEXT( "-"));
    addToolbarButton( TEXT( "Options"), imgOptions, std::bind( &NotepadWindow::Options_onClick, this, std::placeholders::_1, std::placeholders::_2));

    SendMessage( m_toolbar->GetHandle(), TB_SETMAXTEXTROWS, 0, 0);
    SendMessage( m_toolbar->GetHandle(), TB_AUTOSIZE, 0, 0);
}

void NotepadWindow::updateCaption()
{
    thString name = TEXT( "Untitled");

    if ( false == m_filePath.empty())
    {
        const size_t slash = m_filePath.find_last_of( TEXT( "\\/"));
        name = ( thString::npos == slash) ? m_filePath : m_filePath.substr( slash + 1);
    }

    thString caption = TEXT( "Notepad - ");
    caption += name;
    if ( m_editor && m_editor->GetModified())
    {
        caption += TEXT( " *");
    }

    if ( static_cast< thString>( m_form->Text) == caption)
    {
        return;
    }

    m_form->Text = caption;
}

void NotepadWindow::updateStatus()
{
    const thString path = m_filePath.empty() ? thString( TEXT( "Untitled")) : m_filePath;
    const thRichEdit::eLexer lexer = m_editor->GetLexer();
    const thString lexer_name = ( thRichEdit::eLexer::cpp == lexer) ? TEXT( "C/C++") : TEXT( "Plain text");
    m_status->SetText( 0, path);
    m_status->SetText( 1, lexer_name);
}

void NotepadWindow::applyLexer( thRichEdit::eLexer a_lexer)
{
    m_editor->SetLexer( a_lexer);
    syncOptionsRadios();
    updateStatus();
}

void NotepadWindow::syncOptionsRadios()
{
    const bool cpp = ( thRichEdit::eLexer::cpp == m_editor->GetLexer());
    m_radioCpp->SetChecked( cpp);
    m_radioNone->SetChecked( false == cpp);
}

thRichEdit::eLexer NotepadWindow::lexerFromPath( const thString & a_path) const
{
    const thString lower = lowerCopy( a_path);
    const wchar_t * suffixes[] = {
        L".c", L".cc", L".cpp", L".cxx", L".h", L".hh", L".hpp", L".hxx"
    };

    for ( const wchar_t * suffix : suffixes)
    {
        const size_t suffix_len = wcslen( suffix);
        if ( lower.size() >= suffix_len)
        {
            if ( 0 == lower.compare( lower.size() - suffix_len, suffix_len, suffix))
            {
                return thRichEdit::eLexer::cpp;
            }
        }
    }

    return thRichEdit::eLexer::none;
}

bool NotepadWindow::promptToSave()
{
    if (( nullptr == m_editor) || ( false == m_editor->GetModified()))
    {
        return true;
    }

    const thMessageBox::eResult answer = thMessageBox::Show(
        m_form.get(),
        TEXT( "Save changes?"),
        TEXT( "Notepad"),
        thMessageBox::eButtons::yesNoCancel);

    if ( thMessageBox::eResult::cancel == answer)
    {
        return false;
    }

    if ( thMessageBox::eResult::yes == answer)
    {
        return save( m_filePath.empty());
    }

    return true;
}

bool NotepadWindow::writePath( const thString & a_path)
{
    const std::string utf8 = WStringToString( m_editor->GetText());
    thFile file;
    if ( false == file.Open( a_path, thFile::DesiredAccess::generic_write, thFile::CreationDisposition::create_always))
    {
        thMessageBox::Show( m_form.get(), TEXT( "Could not save the file."), TEXT( "Notepad"));
        return false;
    }

    if ( false == utf8.empty())
    {
        std::vector< uint8_t> bytes( utf8.begin(), utf8.end());
        if ( false == file.Write( bytes.data(), bytes.size()))
        {
            thMessageBox::Show( m_form.get(), TEXT( "Could not write the file."), TEXT( "Notepad"));
            return false;
        }
    }

    m_filePath = a_path;
    m_editor->SetSavePoint();
    updateCaption();
    updateStatus();
    return true;
}

bool NotepadWindow::loadPath( const thString & a_path)
{
    thFile file;
    if ( false == file.Open( a_path, thFile::DesiredAccess::generic_read, thFile::CreationDisposition::open_existing))
    {
        thMessageBox::Show( m_form.get(), TEXT( "Could not open the file."), TEXT( "Notepad"));
        return false;
    }

    const size_t size = static_cast< size_t>( file.GetFileSize());
    std::string text;

    if ( size)
    {
        std::vector< uint8_t> buffer( size);
        size_t read = 0;
        if ( false == file.Read( buffer.data(), size, read))
        {
            thMessageBox::Show( m_form.get(), TEXT( "Could not read the file."), TEXT( "Notepad"));
            return false;
        }
        text = bytesToUtf8( buffer.data(), read);
    }

    m_filePath = a_path;
    m_editor->Text = StringToWString( text);
    applyLexer( lexerFromPath( a_path));
    m_editor->EmptyUndoBuffer();
    m_editor->SetSavePoint();
    updateCaption();
    updateStatus();
    return true;
}

bool NotepadWindow::save( bool a_saveAs)
{
    thString path = m_filePath;

    if ( a_saveAs || path.empty())
    {
        thSaveDialog dialog;
        addFileFilters( dialog.Filter);
        if ( false == dialog.Show( m_form.get()))
        {
            return false;
        }
        path = dialog.FileName;
    }

    return writePath( path);
}

thResult_t NotepadWindow::Form_onClose( thObject *, thEventParams_t)
{
    if ( false == promptToSave())
    {
        return 1;
    }
    return 0;
}

thResult_t NotepadWindow::Form_onDestroy( thObject *, thEventParams_t)
{
    if ( m_optionsForm && m_optionsForm->GetHandle())
    {
        m_optionsForm->Destroy();
    }
    return 1;
}

thResult_t NotepadWindow::FileNew_onClick( thObject *, thEventParams_t)
{
    if ( false == promptToSave())
    {
        return 1;
    }

    m_filePath.clear();
    m_editor->Text = TEXT( "");
    applyLexer( thRichEdit::eLexer::none);
    m_editor->EmptyUndoBuffer();
    m_editor->SetSavePoint();
    updateCaption();
    updateStatus();
    return 1;
}

thResult_t NotepadWindow::FileOpen_onClick( thObject *, thEventParams_t)
{
    if ( false == promptToSave())
    {
        return 1;
    }

    thOpenDialog dialog;
    addFileFilters( dialog.Filter);
    if ( dialog.Show( m_form.get()))
    {
        loadPath( dialog.FileName);
    }
    return 1;
}

thResult_t NotepadWindow::FileSave_onClick( thObject *, thEventParams_t)
{
    save( false);
    return 1;
}

thResult_t NotepadWindow::FileSaveAs_onClick( thObject *, thEventParams_t)
{
    save( true);
    return 1;
}

thResult_t NotepadWindow::FileExit_onClick( thObject *, thEventParams_t)
{
    if ( m_form && m_form->GetHandle())
    {
        SendMessage( m_form->GetHandle(), WM_CLOSE, 0, 0);
    }
    return 1;
}

thResult_t NotepadWindow::EditUndo_onClick( thObject *, thEventParams_t)
{
    m_editor->Undo();
    updateCaption();
    return 1;
}

thResult_t NotepadWindow::EditRedo_onClick( thObject *, thEventParams_t)
{
    m_editor->Redo();
    return 1;
}

thResult_t NotepadWindow::EditCut_onClick( thObject *, thEventParams_t)
{
    m_editor->Cut();
    updateCaption();
    return 1;
}

thResult_t NotepadWindow::EditCopy_onClick( thObject *, thEventParams_t)
{
    m_editor->Copy();
    return 1;
}

thResult_t NotepadWindow::EditPaste_onClick( thObject *, thEventParams_t)
{
    m_editor->Paste();
    updateCaption();
    return 1;
}

thResult_t NotepadWindow::EditSelectAll_onClick( thObject *, thEventParams_t)
{
    m_editor->SelectAll();
    return 1;
}

thResult_t NotepadWindow::Options_onClick( thObject *, thEventParams_t)
{
    syncOptionsRadios();
    m_optionsForm->X = m_form->X + 80L;
    m_optionsForm->Y = m_form->Y + 80L;
    m_optionsForm->Show();
    m_optionsForm->SetFocus();
    return 1;
}

thResult_t NotepadWindow::OptionsClose_onClick( thObject *, thEventParams_t)
{
    m_optionsForm->Hide();
    return 1;
}

thResult_t NotepadWindow::OptionsApply_onClick( thObject *, thEventParams_t)
{
    applyLexer( m_radioCpp->GetChecked() ? thRichEdit::eLexer::cpp : thRichEdit::eLexer::none);
    return 1;
}
