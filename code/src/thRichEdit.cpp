#include "thRichEdit.h"
#include "SciLexer.h"
#include "Scintilla.h"

#include <cstring>
#include <uxtheme.h>

#pragma comment( lib, "uxtheme.lib")

/* Defines */
#define CLASS_NAME TEXT( "thRichEdit")
#define WIN32_CLASS_NAME TEXT( "Scintilla")
#define DEFAULT_TEXT TEXT( "")

#define DEFAULT_WIDTH  75
#define DEFAULT_HEIGHT 75

/* Local Memory */
int thRichEdit::m_indexPool = 1;

/* Prototypes */
LRESULT CALLBACK ChildWindProc( HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

static void keepVerticalScrollBarVisible( HWND a_hwnd)
{
    if (( NULL == a_hwnd) || ( FALSE == IsWindow( a_hwnd)))
    {
        return;
    }

    const LONG_PTR style = GetWindowLongPtr( a_hwnd, GWL_STYLE);
    if ( 0 == ( style & WS_VSCROLL))
    {
        SetWindowLongPtr( a_hwnd, GWL_STYLE, style | WS_VSCROLL);
    }

    SCROLLINFO info{};
    info.cbSize = sizeof( info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    GetScrollInfo( a_hwnd, SB_VERT, &info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS | SIF_DISABLENOSCROLL;
    SetScrollInfo( a_hwnd, SB_VERT, &info, FALSE);
    ShowScrollBar( a_hwnd, SB_VERT, TRUE);
}

static LRESULT CALLBACK RichEditScrollProc(
    HWND a_hWnd,
    UINT a_uMsg,
    WPARAM a_wParam,
    LPARAM a_lParam,
    UINT_PTR a_uIdSubclass,
    DWORD_PTR a_dwRefData)
{
    if ( WM_NCDESTROY == a_uMsg)
    {
        RemoveWindowSubclass( a_hWnd, RichEditScrollProc, a_uIdSubclass);
    }

    const LRESULT result = DefSubclassProc( a_hWnd, a_uMsg, a_wParam, a_lParam);

    if (( WM_NCDESTROY != a_uMsg) &&
        ( WM_PAINT != a_uMsg) &&
        ( WM_NCPAINT != a_uMsg) &&
        ( WM_ERASEBKGND != a_uMsg))
    {
        keepVerticalScrollBarVisible( a_hWnd);
    }

    ( void)a_dwRefData;
    return result;
}

static const char g_cppKeyWords[] =

// Standard
"asm auto bool break case catch char class const "
"const_cast continue default delete do double "
"dynamic_cast else enum explicit extern false finally "
"float for friend goto if inline int long mutable "
"namespace new operator private protected public "
"register reinterpret_cast register return short signed "
"sizeof static static_cast struct switch template "
"this throw true try typedef typeid typename "
"union unsigned using virtual void volatile "
"wchar_t while "

// Extended
"__asm __asume __based __box __cdecl __declspec "
"__delegate delegate depreciated dllexport dllimport "
"event __event __except __fastcall __finally __forceinline "
"__int8 __int16 __int32 __int64 __int128 __interface "
"interface __leave naked noinline __noop noreturn "
"nothrow novtable nullptr safecast __stdcall "
"__try __except __finally __unaligned uuid __uuidof "
"__virtual_inheritance";

struct SScintillaColors
{
    int         iItem;
    COLORREF    fore;
};

static COLORREF hexRgb( unsigned int a_hex)
{
    return RGB( ( a_hex >> 16) & 0xFFu, ( a_hex >> 8) & 0xFFu, a_hex & 0xFFu);
}

// VS Code Dark+ token colors
static const COLORREF kDarkBg = hexRgb( 0x1E1E1E);
static const COLORREF kDarkFg = hexRgb( 0xD4D4D4);
static const COLORREF kDarkComment = hexRgb( 0x6A9955);
static const COLORREF kDarkKeyword = hexRgb( 0x569CD6);
static const COLORREF kDarkString = hexRgb( 0xCE9178);
static const COLORREF kDarkNumber = hexRgb( 0xB5CEA8);
static const COLORREF kDarkPreprocessor = hexRgb( 0xC586C0);
static const COLORREF kDarkIdentifier = hexRgb( 0x9CDCFE);
static const COLORREF kDarkType = hexRgb( 0x4EC9B0);
static const COLORREF kDarkCaret = hexRgb( 0xAEAFAD);
static const COLORREF kDarkSel = hexRgb( 0x264F78);

// VS Code Light+ token colors
static const COLORREF kLightBg = hexRgb( 0xFFFFFF);
static const COLORREF kLightFg = hexRgb( 0x000000);
static const COLORREF kLightComment = hexRgb( 0x008000);
static const COLORREF kLightKeyword = hexRgb( 0x0000FF);
static const COLORREF kLightString = hexRgb( 0xA31515);
static const COLORREF kLightNumber = hexRgb( 0x098658);
static const COLORREF kLightPreprocessor = hexRgb( 0xAF00DB);
static const COLORREF kLightIdentifier = hexRgb( 0x001080);
static const COLORREF kLightType = hexRgb( 0x267F99);
static const COLORREF kLightCaret = hexRgb( 0x000000);
static const COLORREF kLightSel = hexRgb( 0xADD6FF);

static const SScintillaColors g_syntaxDark[] =
{
    { SCE_C_DEFAULT, kDarkFg },
    { SCE_C_COMMENT, kDarkComment },
    { SCE_C_COMMENTLINE, kDarkComment },
    { SCE_C_COMMENTDOC, kDarkComment },
    { SCE_C_COMMENTLINEDOC, kDarkComment },
    { SCE_C_NUMBER, kDarkNumber },
    { SCE_C_WORD, kDarkKeyword },
    { SCE_C_WORD2, kDarkType },
    { SCE_C_STRING, kDarkString },
    { SCE_C_CHARACTER, kDarkString },
    { SCE_C_UUID, kDarkType },
    { SCE_C_PREPROCESSOR, kDarkPreprocessor },
    { SCE_C_OPERATOR, kDarkFg },
    { SCE_C_IDENTIFIER, kDarkIdentifier },
    { SCE_C_STRINGEOL, kDarkString },
    { SCE_C_GLOBALCLASS, kDarkType },
    { -1, 0 }
};

static const SScintillaColors g_syntaxLight[] =
{
    { SCE_C_DEFAULT, kLightFg },
    { SCE_C_COMMENT, kLightComment },
    { SCE_C_COMMENTLINE, kLightComment },
    { SCE_C_COMMENTDOC, kLightComment },
    { SCE_C_COMMENTLINEDOC, kLightComment },
    { SCE_C_NUMBER, kLightNumber },
    { SCE_C_WORD, kLightKeyword },
    { SCE_C_WORD2, kLightType },
    { SCE_C_STRING, kLightString },
    { SCE_C_CHARACTER, kLightString },
    { SCE_C_UUID, kLightType },
    { SCE_C_PREPROCESSOR, kLightPreprocessor },
    { SCE_C_OPERATOR, kLightFg },
    { SCE_C_IDENTIFIER, kLightIdentifier },
    { SCE_C_STRINGEOL, kLightString },
    { SCE_C_GLOBALCLASS, kLightType },
    { -1, 0 }
};

void thRichEdit::registerClass()
{
    static bool once = true;

    if ( true == once)
    {
        HINSTANCE application_instance = GetModuleHandle( NULL);

        if ( 0 != Scintilla_RegisterClasses( application_instance))
        {
            once = false;
        }
        else
        {
            MSG_ERROR( TEXT( "Scintilla_RegisterClasses failed with error = 0x%X"), GetLastError());
        }
    }
}

void thRichEdit::SetAStyle( int style, COLORREF fore, COLORREF back = RGB( 0, 0, 0), int size = -1, const char * face = 0)
{
    SendMessage( this->m_hWinHandle, SCI_STYLESETFORE, style, fore);
    SendMessage( this->m_hWinHandle, SCI_STYLESETBACK, style, back);
    if ( size >= 1)
    {
        SendMessage( this->m_hWinHandle, SCI_STYLESETSIZE, style, size);
    }
    if ( face)
    {
        SendMessage( this->m_hWinHandle, SCI_STYLESETFONT, style, reinterpret_cast< LPARAM>( face));
    }
}

void thRichEdit::applyCppLexer()
{
    SendMessage( this->m_hWinHandle, SCI_SETLEXER, SCLEX_CPP, 0);
    SendMessage( this->m_hWinHandle, SCI_SETKEYWORDS, 0, reinterpret_cast< LPARAM>( g_cppKeyWords));
}

void thRichEdit::applyTheme()
{
    const bool dark = ( eTheme::dark == this->m_theme);
    const COLORREF background = dark ? kDarkBg : kLightBg;
    const COLORREF foreground = dark ? kDarkFg : kLightFg;
    const COLORREF caret = dark ? kDarkCaret : kLightCaret;
    const COLORREF selection = dark ? kDarkSel : kLightSel;
    const SScintillaColors * const table = dark ? g_syntaxDark : g_syntaxLight;

    SetAStyle( STYLE_DEFAULT, foreground, background, 10, "Consolas");
    SendMessage( this->m_hWinHandle, SCI_STYLECLEARALL, 0, 0);
    SendMessage( this->m_hWinHandle, SCI_SETCARETFORE, caret, 0);
    SendMessage( this->m_hWinHandle, SCI_SETSELFORE, FALSE, 0);
    SendMessage( this->m_hWinHandle, SCI_SETSELBACK, TRUE, selection);

    for ( long i = 0; table[ i].iItem != -1; i++)
    {
        SetAStyle( table[ i].iItem, table[ i].fore, background);
    }
}

void thRichEdit::SetTheme( eTheme a_theme)
{
    this->m_theme = a_theme;
    this->applyTheme();
}

thRichEdit::eTheme thRichEdit::GetTheme() const
{
    return this->m_theme;
}

void thRichEdit::SetStyle( int a_style, const StyleSettings & a_settings)
{
    SendMessage( this->m_hWinHandle, SCI_STYLESETFORE, a_style, a_settings.Foreground);
    SendMessage( this->m_hWinHandle, SCI_STYLESETBACK, a_style, a_settings.Background);
    SendMessage( this->m_hWinHandle, SCI_STYLESETSIZE, a_style, a_settings.Size > 0 ? a_settings.Size : 10);
    SendMessage( this->m_hWinHandle, SCI_STYLESETBOLD, a_style, a_settings.Bold ? 1 : 0);
    SendMessage( this->m_hWinHandle, SCI_STYLESETITALIC, a_style, a_settings.Italic ? 1 : 0);

    const std::string face = WStringToString( a_settings.Font);
    SendMessage( this->m_hWinHandle, SCI_STYLESETFONT, a_style, reinterpret_cast< LPARAM>( face.c_str()));
}

thRichEdit::StyleSettings thRichEdit::GetStyle( int a_style) const
{
    StyleSettings settings;
    settings.Foreground = static_cast< COLORREF>( SendMessage( this->m_hWinHandle, SCI_STYLEGETFORE, a_style, 0));
    settings.Background = static_cast< COLORREF>( SendMessage( this->m_hWinHandle, SCI_STYLEGETBACK, a_style, 0));
    settings.Size = static_cast< int>( SendMessage( this->m_hWinHandle, SCI_STYLEGETSIZE, a_style, 0));
    settings.Bold = 0 != SendMessage( this->m_hWinHandle, SCI_STYLEGETBOLD, a_style, 0);
    settings.Italic = 0 != SendMessage( this->m_hWinHandle, SCI_STYLEGETITALIC, a_style, 0);

    char face[ 128 ]{};
    SendMessage( this->m_hWinHandle, SCI_STYLEGETFONT, a_style, reinterpret_cast< LPARAM>( face));
    settings.Font = StringToWString( face);
    if ( settings.Size < 1)
    {
        settings.Size = 10;
    }
    if ( settings.Font.empty())
    {
        settings.Font = TEXT( "Courier New");
    }
    return settings;
}

void thRichEdit::CopyDefaultStyleToAll()
{
    SendMessage( this->m_hWinHandle, SCI_STYLECLEARALL, 0, 0);
}

void thRichEdit::SetCaretColor( COLORREF a_color)
{
    SendMessage( this->m_hWinHandle, SCI_SETCARETFORE, a_color, 0);
}

COLORREF thRichEdit::GetCaretColor() const
{
    return static_cast< COLORREF>( SendMessage( this->m_hWinHandle, SCI_GETCARETFORE, 0, 0));
}

thRichEdit::thRichEdit( thWindow * a_pParent, int a_posX, int a_posY)
    :
    thWindow( a_pParent, a_posX, a_posY)
{
    TH_ENTER_FUNCTION;
    BOOL fResult = FALSE;
    this->m_name = CLASS_NAME;

    this->m_sWindowArgs.dwExStyle = 0;
    this->m_sWindowArgs.lpClassName =   WIN32_CLASS_NAME;
    this->m_sWindowArgs.lpWindowName =  DEFAULT_TEXT;
    this->m_sWindowArgs.dwStyle =       WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN | WS_VSCROLL;
    this->m_sWindowArgs.nWidth =        DEFAULT_WIDTH;
    this->m_sWindowArgs.nHeight =       DEFAULT_HEIGHT;
    this->m_sWindowArgs.hMenu =         reinterpret_cast< HMENU>( this->m_id);
    this->m_sWindowArgs.lpParam =       this;

    this->registerClass();

    this->create();

    SetWindowTheme( this->m_hWinHandle, L" ", L" ");

    SendMessage( this->m_hWinHandle, SCI_SETSTYLEBITS, 5, 0);
    SendMessage( this->m_hWinHandle, SCI_SETTABWIDTH, 4, 0);
    SendMessage( this->m_hWinHandle, SCI_SETVSCROLLBAR, TRUE, 0);

    this->applyCppLexer();
    this->SetTheme( eTheme::dark);
    keepVerticalScrollBarVisible( this->m_hWinHandle);

    fResult = SetWindowSubclass( this->m_hWinHandle, ChildWindProc, 0, ( DWORD_PTR)this);

    if ( FALSE == fResult)
    {
        MSG_ERROR( TEXT( "SetWindowSubclass failed with error = 0x%X"), GetLastError());
    }

    if ( FALSE == SetWindowSubclass( this->m_hWinHandle, RichEditScrollProc, 1, reinterpret_cast< DWORD_PTR>( this)))
    {
        MSG_ERROR( TEXT( "SetWindowSubclass RichEditScrollProc failed with error = 0x%X"), GetLastError());
    }

    TH_LEAVE_FUNCTION;
}

thRichEdit::~thRichEdit()
{
    TH_ENTER_OBJECT_FUNCTION;
    TH_LEAVE_OBJECT_FUNCTION;
}

int thRichEdit::getDebugIndex()
{
    TH_ENTER_OBJECT_FUNCTION;
    int dReturn = this->m_indexPool;
    this->m_indexPool++;
    TH_LEAVE_OBJECT_FUNCTION;
    return dReturn;
}

LRESULT thRichEdit::onSetText( LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    LRESULT tResult = 0;
    std::wstring text( ( wchar_t *)a_lParam);

    SendMessage( this->m_hWinHandle, SCI_SETTEXT, 0, ( LPARAM)( WStringToString( text).c_str()));

    tResult = 1;

    TH_LEAVE_OBJECT_FUNCTION;
    return tResult;
}

thString thRichEdit::GetText() const
{
    const int length = static_cast< int>( SendMessage( this->m_hWinHandle, SCI_GETLENGTH, 0, 0));

    if ( length <= 0)
    {
        return thString();
    }

    std::string buffer( static_cast< size_t>( length) + 1, '\0');
    SendMessage( this->m_hWinHandle, SCI_GETTEXT, static_cast< WPARAM>( length) + 1, reinterpret_cast< LPARAM>( &buffer[ 0]));
    buffer.resize( std::strlen( buffer.c_str()));

#ifdef UNICODE
    return StringToWString( buffer);
#else
    return buffer;
#endif
}

void thRichEdit::SetLexer( eLexer a_lexer)
{
    if ( eLexer::cpp == a_lexer)
    {
        this->applyCppLexer();
        return;
    }

    SendMessage( this->m_hWinHandle, SCI_SETLEXER, SCLEX_NULL, 0);
}

thRichEdit::eLexer thRichEdit::GetLexer() const
{
    const int lexer = static_cast< int>( SendMessage( this->m_hWinHandle, SCI_GETLEXER, 0, 0));

    if ( SCLEX_CPP == lexer)
    {
        return eLexer::cpp;
    }

    return eLexer::none;
}

bool thRichEdit::GetReadOnly() const
{
    return 0 != SendMessage( this->m_hWinHandle, SCI_GETREADONLY, 0, 0);
}

void thRichEdit::SetReadOnly( bool a_readOnly)
{
    SendMessage( this->m_hWinHandle, SCI_SETREADONLY, a_readOnly ? 1 : 0, 0);
}

void thRichEdit::Undo()
{
    SendMessage( this->m_hWinHandle, SCI_UNDO, 0, 0);
}

void thRichEdit::Redo()
{
    SendMessage( this->m_hWinHandle, SCI_REDO, 0, 0);
}

void thRichEdit::Cut()
{
    SendMessage( this->m_hWinHandle, SCI_CUT, 0, 0);
}

void thRichEdit::Copy()
{
    SendMessage( this->m_hWinHandle, SCI_COPY, 0, 0);
}

void thRichEdit::Paste()
{
    SendMessage( this->m_hWinHandle, SCI_PASTE, 0, 0);
}

void thRichEdit::Clear()
{
    SendMessage( this->m_hWinHandle, SCI_CLEAR, 0, 0);
}

void thRichEdit::SelectAll()
{
    SendMessage( this->m_hWinHandle, SCI_SELECTALL, 0, 0);
}

bool thRichEdit::CanUndo() const
{
    return 0 != SendMessage( this->m_hWinHandle, SCI_CANUNDO, 0, 0);
}

bool thRichEdit::CanRedo() const
{
    return 0 != SendMessage( this->m_hWinHandle, SCI_CANREDO, 0, 0);
}

bool thRichEdit::CanPaste() const
{
    return 0 != SendMessage( this->m_hWinHandle, SCI_CANPASTE, 0, 0);
}

bool thRichEdit::GetModified() const
{
    return 0 != SendMessage( this->m_hWinHandle, SCI_GETMODIFY, 0, 0);
}

void thRichEdit::SetSavePoint()
{
    SendMessage( this->m_hWinHandle, SCI_SETSAVEPOINT, 0, 0);
}

void thRichEdit::EmptyUndoBuffer()
{
    SendMessage( this->m_hWinHandle, SCI_EMPTYUNDOBUFFER, 0, 0);
}

LRESULT thRichEdit::onContextMenu( WPARAM a_wParam, LPARAM a_lParam)
{
    LRESULT tResult = 0;
    return tResult;
}

LRESULT thRichEdit::processCommandMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    TH_ENTER_OBJECT_FUNCTION;
    LRESULT tResult = 0;

    TH_LEAVE_OBJECT_FUNCTION;
    return tResult;
}

LRESULT thRichEdit::processNotifyMessage( HWND a_hwnd, UINT a_uMsg, WPARAM a_wParam, LPARAM a_lParam)
{
    LRESULT tResult = 0;
    NMHDR * pData = reinterpret_cast< NMHDR *>( a_lParam);

    if ( pData)
    {
    }

    return tResult;
}
