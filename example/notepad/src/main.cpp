#include "thWin32App.h"

#include <algorithm>
#include <cwctype>
#include <sstream>
#include <tchar.h>
#include <vector>

#pragma comment( linker, "/manifestdependency:\"type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' \
language='*'\"")

class NotepadApp;

class ColorSwatch
{
public:
    std::unique_ptr< thLabel>   Label;
    COLORREF                    Color{ RGB( 0, 0, 0) };

    void Create( thWindow * a_parent, int a_x, int a_y, int a_size);
    void SetColor( COLORREF a_color);
};

static LRESULT CALLBACK ColorSwatchProc(
    HWND a_hWnd,
    UINT a_uMsg,
    WPARAM a_wParam,
    LPARAM a_lParam,
    UINT_PTR a_uIdSubclass,
    DWORD_PTR a_dwRefData)
{
    if ( WM_NCDESTROY == a_uMsg)
    {
        RemoveWindowSubclass( a_hWnd, ColorSwatchProc, a_uIdSubclass);
    }

    ColorSwatch * const swatch = reinterpret_cast< ColorSwatch *>( a_dwRefData);

    if (( WM_PAINT == a_uMsg) && swatch)
    {
        PAINTSTRUCT paint{};
        HDC hdc = BeginPaint( a_hWnd, &paint);
        RECT rc{};
        GetClientRect( a_hWnd, &rc);
        HBRUSH fill = CreateSolidBrush( swatch->Color);
        FillRect( hdc, &rc, fill);
        DeleteObject( fill);
        FrameRect( hdc, &rc, static_cast< HBRUSH>( GetStockObject( BLACK_BRUSH)));
        EndPaint( a_hWnd, &paint);
        return 0;
    }

    if ( WM_ERASEBKGND == a_uMsg)
    {
        return 1;
    }

    return DefSubclassProc( a_hWnd, a_uMsg, a_wParam, a_lParam);
}

void ColorSwatch::Create( thWindow * a_parent, int a_x, int a_y, int a_size)
{
    Label = std::make_unique< thLabel>( a_parent, a_x, a_y);
    Label->Width = a_size;
    Label->Height = a_size;
    Label->Text = TEXT( "");
    SetWindowSubclass( Label->GetHandle(), ColorSwatchProc, 2, reinterpret_cast< DWORD_PTR>( this));
}

void ColorSwatch::SetColor( COLORREF a_color)
{
    Color = a_color;
    if ( Label && Label->GetHandle())
    {
        InvalidateRect( Label->GetHandle(), NULL, TRUE);
    }
}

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
    std::unique_ptr< thGroupBox>    m_styleGroup;
    std::unique_ptr< thLabel>       m_themeLabel;
    std::unique_ptr< thComboBox>    m_themeCombo;
    std::unique_ptr< thButton>      m_saveThemeButton;
    std::unique_ptr< thButton>      m_loadThemeButton;
    std::unique_ptr< thLabel>       m_languageLabel;
    std::unique_ptr< thListBox>     m_languageList;
    std::unique_ptr< thLabel>       m_styleLabel;
    std::unique_ptr< thListBox>     m_styleList;
    std::unique_ptr< thLabel>       m_foreLabel;
    std::unique_ptr< ColorSwatch>   m_foreSwatch;
    std::unique_ptr< thButton>      m_foreButton;
    std::unique_ptr< thLabel>       m_backLabel;
    std::unique_ptr< ColorSwatch>   m_backSwatch;
    std::unique_ptr< thButton>      m_backButton;
    std::unique_ptr< thLabel>       m_fontLabel;
    std::unique_ptr< thComboBox>    m_fontCombo;
    std::unique_ptr< thLabel>       m_sizeLabel;
    std::unique_ptr< thComboBox>    m_sizeCombo;
    std::unique_ptr< thCheckBox>    m_boldCheck;
    std::unique_ptr< thCheckBox>    m_italicCheck;
    std::unique_ptr< thButton>      m_fontDialogButton;
    std::unique_ptr< thLabel>       m_previewLabel;
    std::unique_ptr< thRichEdit>    m_preview;
    std::unique_ptr< thButton>      m_applyButton;
    std::unique_ptr< thButton>      m_resetButton;

    thString                        m_filePath;

    void                updateCaption();

private:
    struct StyleItem
    {
        thString                    Name;
        int                         Id;
        thRichEdit::StyleSettings   Settings;
    };

    std::vector< StyleItem>         m_globalStyles;
    std::vector< StyleItem>         m_cppStyles;
    bool                            m_loadingStyleUi{ false };

    void                addFileFilters( thDialogFilter & a_filter);
    void                addToolbarButton( const thString & a_text, int a_image, thEventCallbackFunc_t a_fn);
    void                createToolbar();
    void                createOptionsForm();
    void                initStyleNames();
    void                copyStylesFrom( thRichEdit & a_edit);
    void                applyBuiltinTheme( thRichEdit::eTheme a_theme);
    void                initFactoryStyles();
    void                loadStylesFromEditor();
    bool                saveThemeFile( const thString & a_path);
    bool                loadThemeFile( const thString & a_path);
    static bool         parseColor( const thString & a_text, COLORREF & a_color);
    void                addThemeFilters( thDialogFilter & a_filter);
    void                fillStyleList();
    void                loadSelectedStyleToUi();
    void                saveUiToSelectedStyle();
    void                selectComboText( thComboBox & a_combo, const thString & a_text);
    void                applyStylesTo( thRichEdit & a_edit, thRichEdit::eLexer a_lexer);
    void                fillPreviewText();
    void                refreshPreview();
    StyleItem *         selectedStyle();
    void                updateColorButton( thButton & a_button, ColorSwatch & a_swatch, COLORREF a_color);
    static thString     colorToText( COLORREF a_color);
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
    thResult_t          OptionsReset_onClick( thObject *, thEventParams_t);
    thResult_t          ThemeCombo_onChange( thObject *, thEventParams_t);
    thResult_t          SaveTheme_onClick( thObject *, thEventParams_t);
    thResult_t          LoadTheme_onClick( thObject *, thEventParams_t);
    thResult_t          LanguageList_onChange( thObject *, thEventParams_t);
    thResult_t          StyleList_onChange( thObject *, thEventParams_t);
    thResult_t          ForeColor_onClick( thObject *, thEventParams_t);
    thResult_t          BackColor_onClick( thObject *, thEventParams_t);
    thResult_t          FontCombo_onChange( thObject *, thEventParams_t);
    thResult_t          SizeCombo_onChange( thObject *, thEventParams_t);
    thResult_t          StyleFlag_onClick( thObject *, thEventParams_t);
    thResult_t          FontDialog_onClick( thObject *, thEventParams_t);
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

    createOptionsForm();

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

void NotepadWindow::addThemeFilters( thDialogFilter & a_filter)
{
    thDialogFilterItem theme( TEXT( "Theme"), TEXT( "*.theme"));
    thDialogFilterItem all( TEXT( "All"), TEXT( "*.*"));
    a_filter.Add( theme);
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

void NotepadWindow::initStyleNames()
{
    m_globalStyles = {
        { TEXT( "Default"), thRichEdit::StyleId::Default, {} }
    };

    m_cppStyles = {
        { TEXT( "Default"),        thRichEdit::StyleId::CppDefault,       {} },
        { TEXT( "Comment"),        thRichEdit::StyleId::CppComment,       {} },
        { TEXT( "Line comment"),   thRichEdit::StyleId::CppCommentLine,   {} },
        { TEXT( "Doc comment"),    thRichEdit::StyleId::CppCommentDoc,    {} },
        { TEXT( "Number"),         thRichEdit::StyleId::CppNumber,        {} },
        { TEXT( "Keyword"),        thRichEdit::StyleId::CppWord,          {} },
        { TEXT( "String"),         thRichEdit::StyleId::CppString,        {} },
        { TEXT( "Character"),      thRichEdit::StyleId::CppCharacter,     {} },
        { TEXT( "Preprocessor"),   thRichEdit::StyleId::CppPreprocessor,  {} },
        { TEXT( "Operator"),       thRichEdit::StyleId::CppOperator,      {} },
        { TEXT( "Identifier"),     thRichEdit::StyleId::CppIdentifier,    {} }
    };
}

void NotepadWindow::copyStylesFrom( thRichEdit & a_edit)
{
    for ( StyleItem & item : m_globalStyles)
    {
        item.Settings = a_edit.GetStyle( item.Id);
    }
    for ( StyleItem & item : m_cppStyles)
    {
        item.Settings = a_edit.GetStyle( item.Id);
    }
}

void NotepadWindow::applyBuiltinTheme( thRichEdit::eTheme a_theme)
{
    if ( m_globalStyles.empty())
    {
        initStyleNames();
    }

    thRichEdit * source = m_preview ? m_preview.get() : m_editor.get();
    if ( nullptr == source)
    {
        return;
    }

    source->SetTheme( a_theme);
    copyStylesFrom( *source);
}

void NotepadWindow::initFactoryStyles()
{
    initStyleNames();

    thRichEdit::eTheme theme = thRichEdit::eTheme::dark;
    if ( m_themeCombo && ( 1 == m_themeCombo->Items.ItemIndex()))
    {
        theme = thRichEdit::eTheme::light;
    }

    applyBuiltinTheme( theme);
}

void NotepadWindow::createOptionsForm()
{
    initFactoryStyles();

    m_optionsForm = std::make_unique< thForm>();
    m_optionsForm->Width = 640;
    m_optionsForm->Height = 600;
    m_optionsForm->Text = TEXT( "Options");
    m_optionsForm->Resizable = false;
    m_optionsForm->OnClose = std::bind( &NotepadWindow::OptionsClose_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_syntaxGroup = std::make_unique< thGroupBox>( m_optionsForm.get(), 12, 8);
    m_syntaxGroup->Width = 616;
    m_syntaxGroup->Height = 64;
    m_syntaxGroup->Text = TEXT( "Language");

    m_radioNone = std::make_unique< thRadioButton>( m_optionsForm.get(), 28, 32);
    m_radioNone->Text = TEXT( "None");
    m_radioNone->Width = 120;
    SetWindowLongPtr( m_radioNone->GetHandle(), GWL_STYLE,
        GetWindowLongPtr( m_radioNone->GetHandle(), GWL_STYLE) | WS_GROUP);
    m_radioNone->SetChecked( true);

    m_radioCpp = std::make_unique< thRadioButton>( m_optionsForm.get(), 160, 32);
    m_radioCpp->Text = TEXT( "C / C++  (.c .cpp .h .hpp)");
    m_radioCpp->Width = 280;

    m_styleGroup = std::make_unique< thGroupBox>( m_optionsForm.get(), 12, 80);
    m_styleGroup->Width = 616;
    m_styleGroup->Height = 500;
    m_styleGroup->Text = TEXT( "Style configurator");

    m_themeLabel = std::make_unique< thLabel>( m_optionsForm.get(), 28, 102);
    m_themeLabel->Text = TEXT( "Color scheme");
    m_themeLabel->Width = 100;

    m_themeCombo = std::make_unique< thComboBox>( m_optionsForm.get(), 130, 100, thComboBox::eStyle::list);
    m_themeCombo->Width = 140;
    m_themeCombo->Items.Add( TEXT( "Dark"));
    m_themeCombo->Items.Add( TEXT( "Light"));
    m_themeCombo->Items.SetItemIndex( 0);
    m_themeCombo->OnSelectChange = std::bind( &NotepadWindow::ThemeCombo_onChange, this, std::placeholders::_1, std::placeholders::_2);

    m_saveThemeButton = std::make_unique< thButton>( m_optionsForm.get(), 280, 100);
    m_saveThemeButton->Text = TEXT( "Save...");
    m_saveThemeButton->Width = 80;
    m_saveThemeButton->OnClick = std::bind( &NotepadWindow::SaveTheme_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_loadThemeButton = std::make_unique< thButton>( m_optionsForm.get(), 366, 100);
    m_loadThemeButton->Text = TEXT( "Load...");
    m_loadThemeButton->Width = 80;
    m_loadThemeButton->OnClick = std::bind( &NotepadWindow::LoadTheme_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_languageLabel = std::make_unique< thLabel>( m_optionsForm.get(), 28, 136);
    m_languageLabel->Text = TEXT( "Language");
    m_languageLabel->Width = 160;

    m_languageList = std::make_unique< thListBox>( m_optionsForm.get(), 28, 156);
    m_languageList->Width = 160;
    m_languageList->Height = 140;
    m_languageList->Items.Add( TEXT( "Global"));
    m_languageList->Items.Add( TEXT( "C / C++"));
    m_languageList->Items.SetItemIndex( 0);
    m_languageList->OnSelectionChange = std::bind( &NotepadWindow::LanguageList_onChange, this, std::placeholders::_1, std::placeholders::_2);

    m_styleLabel = std::make_unique< thLabel>( m_optionsForm.get(), 200, 136);
    m_styleLabel->Text = TEXT( "Style");
    m_styleLabel->Width = 200;

    m_styleList = std::make_unique< thListBox>( m_optionsForm.get(), 200, 156);
    m_styleList->Width = 200;
    m_styleList->Height = 140;
    m_styleList->OnSelectionChange = std::bind( &NotepadWindow::StyleList_onChange, this, std::placeholders::_1, std::placeholders::_2);

    m_foreLabel = std::make_unique< thLabel>( m_optionsForm.get(), 420, 136);
    m_foreLabel->Text = TEXT( "Foreground");
    m_foreLabel->Width = 180;

    m_foreSwatch = std::make_unique< ColorSwatch>();
    m_foreSwatch->Create( m_optionsForm.get(), 420, 156, 26);
    m_foreSwatch->Label->OnClick = std::bind( &NotepadWindow::ForeColor_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_foreButton = std::make_unique< thButton>( m_optionsForm.get(), 450, 156);
    m_foreButton->Width = 150;
    m_foreButton->Height = 26;
    m_foreButton->OnClick = std::bind( &NotepadWindow::ForeColor_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_backLabel = std::make_unique< thLabel>( m_optionsForm.get(), 420, 188);
    m_backLabel->Text = TEXT( "Background");
    m_backLabel->Width = 180;

    m_backSwatch = std::make_unique< ColorSwatch>();
    m_backSwatch->Create( m_optionsForm.get(), 420, 208, 26);
    m_backSwatch->Label->OnClick = std::bind( &NotepadWindow::BackColor_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_backButton = std::make_unique< thButton>( m_optionsForm.get(), 450, 208);
    m_backButton->Width = 150;
    m_backButton->Height = 26;
    m_backButton->OnClick = std::bind( &NotepadWindow::BackColor_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_fontLabel = std::make_unique< thLabel>( m_optionsForm.get(), 420, 242);
    m_fontLabel->Text = TEXT( "Font");
    m_fontLabel->Width = 80;

    m_fontCombo = std::make_unique< thComboBox>( m_optionsForm.get(), 420, 262, thComboBox::eStyle::dropdown);
    m_fontCombo->Width = 180;
    m_fontCombo->Items.Add( TEXT( "Courier New"));
    m_fontCombo->Items.Add( TEXT( "Consolas"));
    m_fontCombo->Items.Add( TEXT( "Lucida Console"));
    m_fontCombo->Items.Add( TEXT( "Cascadia Mono"));
    m_fontCombo->Items.Add( TEXT( "Fixedsys"));
    m_fontCombo->Items.Add( TEXT( "Segoe UI"));
    m_fontCombo->OnSelectChange = std::bind( &NotepadWindow::FontCombo_onChange, this, std::placeholders::_1, std::placeholders::_2);

    m_sizeLabel = std::make_unique< thLabel>( m_optionsForm.get(), 420, 294);
    m_sizeLabel->Text = TEXT( "Size");
    m_sizeLabel->Width = 80;

    m_sizeCombo = std::make_unique< thComboBox>( m_optionsForm.get(), 420, 314, thComboBox::eStyle::dropdown);
    m_sizeCombo->Width = 80;
    const int sizes[] = { 8, 9, 10, 11, 12, 14, 16, 18, 20, 24 };
    for ( int size : sizes)
    {
        m_sizeCombo->Items.Add( NumToString( size));
    }
    m_sizeCombo->OnSelectChange = std::bind( &NotepadWindow::SizeCombo_onChange, this, std::placeholders::_1, std::placeholders::_2);

    m_boldCheck = std::make_unique< thCheckBox>( m_optionsForm.get(), 420, 348);
    m_boldCheck->Text = TEXT( "Bold");
    m_boldCheck->Width = 80;
    m_boldCheck->OnClick = std::bind( &NotepadWindow::StyleFlag_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_italicCheck = std::make_unique< thCheckBox>( m_optionsForm.get(), 510, 348);
    m_italicCheck->Text = TEXT( "Italic");
    m_italicCheck->Width = 90;
    m_italicCheck->OnClick = std::bind( &NotepadWindow::StyleFlag_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_fontDialogButton = std::make_unique< thButton>( m_optionsForm.get(), 420, 380);
    m_fontDialogButton->Text = TEXT( "Font...");
    m_fontDialogButton->Width = 90;
    m_fontDialogButton->OnClick = std::bind( &NotepadWindow::FontDialog_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_previewLabel = std::make_unique< thLabel>( m_optionsForm.get(), 28, 308);
    m_previewLabel->Text = TEXT( "Preview");
    m_previewLabel->Width = 120;

    m_preview = std::make_unique< thRichEdit>( m_optionsForm.get(), 28, 328);
    m_preview->Width = 372;
    m_preview->Height = 168;
    fillPreviewText();
    m_preview->SetReadOnly( true);

    m_applyButton = std::make_unique< thButton>( m_optionsForm.get(), 420, 472);
    m_applyButton->Text = TEXT( "Apply");
    m_applyButton->Width = 90;
    m_applyButton->OnClick = std::bind( &NotepadWindow::OptionsApply_onClick, this, std::placeholders::_1, std::placeholders::_2);

    m_resetButton = std::make_unique< thButton>( m_optionsForm.get(), 520, 472);
    m_resetButton->Text = TEXT( "Reset");
    m_resetButton->Width = 80;
    m_resetButton->OnClick = std::bind( &NotepadWindow::OptionsReset_onClick, this, std::placeholders::_1, std::placeholders::_2);

    fillStyleList();
    loadSelectedStyleToUi();
    refreshPreview();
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

void NotepadWindow::loadStylesFromEditor()
{
    for ( StyleItem & item : m_globalStyles)
    {
        item.Settings = m_editor->GetStyle( item.Id);
    }
    for ( StyleItem & item : m_cppStyles)
    {
        item.Settings = m_editor->GetStyle( item.Id);
    }
}

void NotepadWindow::fillStyleList()
{
    m_loadingStyleUi = true;
    while ( m_styleList->Items.GetCount() > 0)
    {
        m_styleList->Items.Remove( 0);
    }

    const std::vector< StyleItem> & styles = ( 0 == m_languageList->Items.ItemIndex()) ? m_globalStyles : m_cppStyles;
    for ( const StyleItem & item : styles)
    {
        m_styleList->Items.Add( item.Name);
    }

    if ( m_styleList->Items.GetCount() > 0)
    {
        m_styleList->Items.SetItemIndex( 0);
    }
    m_loadingStyleUi = false;
}

NotepadWindow::StyleItem * NotepadWindow::selectedStyle()
{
    const int language = m_languageList->Items.ItemIndex();
    const int style = m_styleList->Items.ItemIndex();
    std::vector< StyleItem> & styles = ( 0 == language) ? m_globalStyles : m_cppStyles;
    if (( style < 0) || ( style >= static_cast< int>( styles.size())))
    {
        return nullptr;
    }
    return &styles[ static_cast< size_t>( style)];
}

thString NotepadWindow::colorToText( COLORREF a_color)
{
    TCHAR buffer[ 16 ]{};
    _stprintf_s( buffer, TEXT( "#%02X%02X%02X"), GetRValue( a_color), GetGValue( a_color), GetBValue( a_color));
    return thString( buffer);
}

bool NotepadWindow::parseColor( const thString & a_text, COLORREF & a_color)
{
    unsigned int red = 0;
    unsigned int green = 0;
    unsigned int blue = 0;
    if ( 3 != _stscanf_s( a_text.c_str(), TEXT( "#%02X%02X%02X"), &red, &green, &blue))
    {
        return false;
    }

    a_color = RGB( red, green, blue);
    return true;
}

bool NotepadWindow::saveThemeFile( const thString & a_path)
{
    saveUiToSelectedStyle();

    thString body = TEXT( "NotepadTheme 1\r\n");
    auto appendItems = [ &]( const std::vector< StyleItem> & a_items)
    {
        for ( const StyleItem & item : a_items)
        {
            TCHAR line[ 512 ]{};
            _stprintf_s(
                line,
                TEXT( "%d %s %s %d %d %d %s\r\n"),
                item.Id,
                colorToText( item.Settings.Foreground).c_str(),
                colorToText( item.Settings.Background).c_str(),
                item.Settings.Size,
                item.Settings.Bold ? 1 : 0,
                item.Settings.Italic ? 1 : 0,
                item.Settings.Font.c_str());
            body += line;
        }
    };

    appendItems( m_globalStyles);
    appendItems( m_cppStyles);

    const std::string utf8 = WStringToString( body);
    thFile file;
    if ( false == file.Open( a_path, thFile::DesiredAccess::generic_write, thFile::CreationDisposition::create_always))
    {
        thMessageBox::Show( m_optionsForm.get(), TEXT( "Could not save the theme."), TEXT( "Options"));
        return false;
    }

    std::vector< uint8_t> bytes( utf8.begin(), utf8.end());
    if ( false == file.Write( bytes.data(), bytes.size()))
    {
        thMessageBox::Show( m_optionsForm.get(), TEXT( "Could not write the theme."), TEXT( "Options"));
        return false;
    }

    return true;
}

bool NotepadWindow::loadThemeFile( const thString & a_path)
{
    thFile file;
    if ( false == file.Open( a_path, thFile::DesiredAccess::generic_read, thFile::CreationDisposition::open_existing))
    {
        thMessageBox::Show( m_optionsForm.get(), TEXT( "Could not open the theme."), TEXT( "Options"));
        return false;
    }

    const size_t size = static_cast< size_t>( file.GetFileSize());
    std::string utf8;
    if ( size)
    {
        std::vector< uint8_t> buffer( size);
        size_t read = 0;
        if ( false == file.Read( buffer.data(), size, read))
        {
            thMessageBox::Show( m_optionsForm.get(), TEXT( "Could not read the theme."), TEXT( "Options"));
            return false;
        }
        utf8.assign( reinterpret_cast< char *>( buffer.data()), read);
    }

    const thString text = StringToWString( utf8);
    if ( m_globalStyles.empty())
    {
        initStyleNames();
    }

    std::wistringstream stream( text);
    std::wstring line;
    while ( std::getline( stream, line))
    {
        if (( false == line.empty()) && ( L'\r' == line.back()))
        {
            line.pop_back();
        }
        if ( line.empty() || ( L'#' == line[ 0]))
        {
            continue;
        }
        if ( 0 == line.find( L"NotepadTheme"))
        {
            continue;
        }

        std::wistringstream row( line);
        int id = 0;
        int size = 10;
        int bold = 0;
        int italic = 0;
        std::wstring fore;
        std::wstring back;
        if ( !( row >> id >> fore >> back >> size >> bold >> italic))
        {
            continue;
        }

        std::wstring font;
        std::getline( row, font);
        while (( false == font.empty()) && ( L' ' == font.front()))
        {
            font.erase( font.begin());
        }
        if ( font.empty())
        {
            font = L"Consolas";
        }

        COLORREF foreground = RGB( 0, 0, 0);
        COLORREF background = RGB( 255, 255, 255);
        if ( false == parseColor( fore, foreground))
        {
            continue;
        }
        if ( false == parseColor( back, background))
        {
            continue;
        }

        auto apply = [ &]( std::vector< StyleItem> & a_items)
        {
            for ( StyleItem & item : a_items)
            {
                if ( item.Id == id)
                {
                    item.Settings.Foreground = foreground;
                    item.Settings.Background = background;
                    item.Settings.Size = ( size > 0) ? size : 10;
                    item.Settings.Bold = ( 0 != bold);
                    item.Settings.Italic = ( 0 != italic);
                    item.Settings.Font = font;
                }
            }
        };

        apply( m_globalStyles);
        apply( m_cppStyles);
    }

    return true;
}

void NotepadWindow::updateColorButton( thButton & a_button, ColorSwatch & a_swatch, COLORREF a_color)
{
    a_button.Text = colorToText( a_color);
    a_swatch.SetColor( a_color);
}

void NotepadWindow::selectComboText( thComboBox & a_combo, const thString & a_text)
{
    const int count = a_combo.Items.GetCount();
    for ( int i = 0; i < count; ++i)
    {
        if ( a_combo.Items[ i].GetText() == a_text)
        {
            a_combo.Items.SetItemIndex( i);
            return;
        }
    }
    a_combo.Items.Add( a_text);
    a_combo.Items.SetItemIndex( a_combo.Items.GetCount() - 1);
}

void NotepadWindow::loadSelectedStyleToUi()
{
    StyleItem * item = selectedStyle();
    if ( nullptr == item)
    {
        return;
    }

    m_loadingStyleUi = true;
    updateColorButton( *m_foreButton, *m_foreSwatch, item->Settings.Foreground);
    updateColorButton( *m_backButton, *m_backSwatch, item->Settings.Background);
    selectComboText( *m_fontCombo, item->Settings.Font);
    selectComboText( *m_sizeCombo, NumToString( item->Settings.Size));
    m_boldCheck->SetChecked( item->Settings.Bold);
    m_italicCheck->SetChecked( item->Settings.Italic);
    m_loadingStyleUi = false;
}

void NotepadWindow::saveUiToSelectedStyle()
{
    if ( m_loadingStyleUi)
    {
        return;
    }

    StyleItem * item = selectedStyle();
    if ( nullptr == item)
    {
        return;
    }

    const int fontIndex = m_fontCombo->Items.ItemIndex();
    if ( fontIndex >= 0)
    {
        item->Settings.Font = m_fontCombo->Items[ fontIndex].GetText();
    }
    else
    {
        item->Settings.Font = static_cast< thString>( m_fontCombo->Text);
    }

    const int sizeIndex = m_sizeCombo->Items.ItemIndex();
    if ( sizeIndex >= 0)
    {
        item->Settings.Size = _ttoi( m_sizeCombo->Items[ sizeIndex].GetText().c_str());
    }
    else
    {
        item->Settings.Size = _ttoi( static_cast< thString>( m_sizeCombo->Text).c_str());
    }
    if ( item->Settings.Size < 1)
    {
        item->Settings.Size = 10;
    }

    item->Settings.Bold = m_boldCheck->GetChecked();
    item->Settings.Italic = m_italicCheck->GetChecked();
}

void NotepadWindow::applyStylesTo( thRichEdit & a_edit, thRichEdit::eLexer a_lexer)
{
    if ( false == m_globalStyles.empty())
    {
        a_edit.SetStyle( m_globalStyles[ 0].Id, m_globalStyles[ 0].Settings);
        a_edit.CopyDefaultStyleToAll();
        a_edit.SetCaretColor( m_globalStyles[ 0].Settings.Foreground);
    }

    for ( const StyleItem & item : m_cppStyles)
    {
        a_edit.SetStyle( item.Id, item.Settings);
    }

    a_edit.SetLexer( a_lexer);
}

void NotepadWindow::fillPreviewText()
{
    const bool readOnly = m_preview->GetReadOnly();
    if ( readOnly)
    {
        m_preview->SetReadOnly( false);
    }

    m_preview->Text = TEXT(
        "#include <stdio.h>\n"
        "// line comment\n"
        "int main() {\n"
        "    const char *s = \"hi\";\n"
        "    return 42;\n"
        "}\n");

    if ( readOnly)
    {
        m_preview->SetReadOnly( true);
    }
}

void NotepadWindow::refreshPreview()
{
    fillPreviewText();
    applyStylesTo( *m_preview, thRichEdit::eLexer::cpp);
}

thResult_t NotepadWindow::Options_onClick( thObject *, thEventParams_t)
{
    syncOptionsRadios();
    m_loadingStyleUi = true;
    if ( m_editor && ( thRichEdit::eTheme::light == m_editor->GetTheme()))
    {
        m_themeCombo->Items.SetItemIndex( 1);
    }
    else
    {
        m_themeCombo->Items.SetItemIndex( 0);
    }
    m_loadingStyleUi = false;
    loadStylesFromEditor();
    fillStyleList();
    loadSelectedStyleToUi();
    refreshPreview();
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
    saveUiToSelectedStyle();
    const thRichEdit::eLexer lexer = m_radioCpp->GetChecked() ? thRichEdit::eLexer::cpp : thRichEdit::eLexer::none;
    applyStylesTo( *m_editor, lexer);
    applyLexer( lexer);
    refreshPreview();
    return 1;
}

thResult_t NotepadWindow::OptionsReset_onClick( thObject *, thEventParams_t)
{
    initFactoryStyles();
    fillStyleList();
    loadSelectedStyleToUi();
    refreshPreview();
    return 1;
}

thResult_t NotepadWindow::ThemeCombo_onChange( thObject *, thEventParams_t)
{
    if ( m_loadingStyleUi)
    {
        return 1;
    }

    const thRichEdit::eTheme theme = ( 1 == m_themeCombo->Items.ItemIndex())
        ? thRichEdit::eTheme::light
        : thRichEdit::eTheme::dark;
    applyBuiltinTheme( theme);
    loadSelectedStyleToUi();
    refreshPreview();
    return 1;
}

thResult_t NotepadWindow::SaveTheme_onClick( thObject *, thEventParams_t)
{
    thSaveDialog dialog;
    addThemeFilters( dialog.Filter);
    if ( dialog.Show( m_optionsForm.get()))
    {
        saveThemeFile( dialog.FileName);
    }
    return 1;
}

thResult_t NotepadWindow::LoadTheme_onClick( thObject *, thEventParams_t)
{
    thOpenDialog dialog;
    addThemeFilters( dialog.Filter);
    if ( dialog.Show( m_optionsForm.get()))
    {
        if ( loadThemeFile( dialog.FileName))
        {
            loadSelectedStyleToUi();
            refreshPreview();
        }
    }
    return 1;
}

thResult_t NotepadWindow::LanguageList_onChange( thObject *, thEventParams_t)
{
    if ( m_loadingStyleUi)
    {
        return 1;
    }
    saveUiToSelectedStyle();
    fillStyleList();
    loadSelectedStyleToUi();
    return 1;
}

thResult_t NotepadWindow::StyleList_onChange( thObject *, thEventParams_t)
{
    if ( m_loadingStyleUi)
    {
        return 1;
    }
    saveUiToSelectedStyle();
    loadSelectedStyleToUi();
    return 1;
}

thResult_t NotepadWindow::ForeColor_onClick( thObject *, thEventParams_t)
{
    StyleItem * item = selectedStyle();
    if ( nullptr == item)
    {
        return 1;
    }

    thColorDialog dialog;
    dialog.Color = thColor( item->Settings.Foreground);
    if ( dialog.Show( m_optionsForm.get()))
    {
        item->Settings.Foreground = dialog.Color.Native();
        updateColorButton( *m_foreButton, *m_foreSwatch, item->Settings.Foreground);
        refreshPreview();
    }
    return 1;
}

thResult_t NotepadWindow::BackColor_onClick( thObject *, thEventParams_t)
{
    StyleItem * item = selectedStyle();
    if ( nullptr == item)
    {
        return 1;
    }

    thColorDialog dialog;
    dialog.Color = thColor( item->Settings.Background);
    if ( dialog.Show( m_optionsForm.get()))
    {
        item->Settings.Background = dialog.Color.Native();
        updateColorButton( *m_backButton, *m_backSwatch, item->Settings.Background);
        refreshPreview();
    }
    return 1;
}

thResult_t NotepadWindow::FontCombo_onChange( thObject *, thEventParams_t)
{
    saveUiToSelectedStyle();
    refreshPreview();
    return 1;
}

thResult_t NotepadWindow::SizeCombo_onChange( thObject *, thEventParams_t)
{
    saveUiToSelectedStyle();
    refreshPreview();
    return 1;
}

thResult_t NotepadWindow::StyleFlag_onClick( thObject *, thEventParams_t)
{
    saveUiToSelectedStyle();
    refreshPreview();
    return 1;
}

thResult_t NotepadWindow::FontDialog_onClick( thObject *, thEventParams_t)
{
    StyleItem * item = selectedStyle();
    if ( nullptr == item)
    {
        return 1;
    }

    thFontDialog dialog;
    dialog.FaceName = item->Settings.Font;
    dialog.Size = item->Settings.Size;
    dialog.Color = thColor( item->Settings.Foreground);
    if ( dialog.Show( m_optionsForm.get()))
    {
        item->Settings.Font = dialog.FaceName;
        if ( dialog.Size > 0)
        {
            item->Settings.Size = dialog.Size;
        }
        item->Settings.Foreground = dialog.Color.Native();
        loadSelectedStyleToUi();
        refreshPreview();
    }
    return 1;
}
