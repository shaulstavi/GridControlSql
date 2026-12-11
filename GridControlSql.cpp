// Copyright (c) 2026 Shaul Stavi. All rights reserved. See LICENSE.
// WindowsProject3.cpp : Defines the entry point for the application.
//
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include "framework.h"
#include "GridControlSql.h"
#include <sstream>
#include <comutil.h>
#define MAX_LOADSTRING 100

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
// Replace _NORMAL_BLOCK with _CLIENT_BLOCK if you want the
// allocations to be of _CLIENT_BLOCK type
#else
#define DBG_NEW new
#endif


// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name
WCHAR szWindowClassCombo[MAX_LOADSTRING];            // the main window class name
int gPage;

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK    WndProcCombo(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
// Project1.cpp : Defines the entry point for the application.
//
#import "msado15.dll" no_namespace rename("EOF", "EndOfFile")  
#include "framework.h"
#include <tchar.h>
#include <windows.h>
#include<string>
using namespace std;
//#include <windows.h>
#include <usp10.h>
#include <atlstr.h>
#include <atlsafe.h>
#include <strsafe.h>
#include <wtypesbase.h>
#include <wchar.h>
#include <time.h>
#include <iostream>
//#include <wchar.h>ear

_RecordsetPtr pRstEmployees = NULL;
_ConnectionPtr pConn = NULL;

//#include <Oleauto.h>
// selection and cursor positions
#pragma comment(lib, "usp10.lib")
//#pragma warning(disable : 4996) //_CRT_SECURE_NO_WARNINGS

#define MAX_LOADSTRING 100
#define HEADER_CX        60
#define SCROLL_STEP      300
#define GET_X_LPARAM(lp)                        ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp)                        ((int)(short)HIWORD(lp))

// Global Variables:

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
ATOM                MyRegisterClassCombo(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK    WndProcCombo(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

#define CUSTOM_WC              _T("CustomControl")
static const TCHAR* lpszLines[] = {
    _T("Line 1"),
    _T("Line 2"),
    _T("Line 3"),
    _T("Line 4"),
    _T("Line 5"),
    _T("Line 6"),
    _T("Line 7"),
    _T("Line 8"),
    _T("Line 9"),
    _T("Line 10"),
    _T("Line 11"),
    _T("Line 12"),
    _T("Line 13"),
    _T("Line 14"),
    _T("Line 15"),
    _T("Line 16"),
    _T("Line 17"),
    _T("Line 18"),
    _T("Line 19"),
    _T("Line 20"),
    _T("Line 21"),
    _T("Line 22"),
    _T("Line 23"),
    _T("Line 24"),
    _T("Line 25"),
    _T("Line 26"),
    _T("Line 27"),
    _T("Line 28"),
    _T("Line 29"),
    _T("Line 30"),
    _T("Line 31"),
    _T("Line 32"),
    _T("Line 33"),
    _T("Line 34"),
    _T("Line 25"),
    _T("Line 36"),
    _T("Line 37"),
    _T("Line 38"),
    _T("Line 39"),
    _T("Line 40")
};

int RecordsetPage = 200;
static int nLines = 100;// (sizeof(lpszLines) / sizeof(lpszLines[0]));
IStream* m_pStream = NULL;

// Data of the custom control.
typedef struct CustomData {
    HWND hwnd;
    HFONT hFont;
    UINT cyFont;
} CustomData;

HFONT		g_hFont;
LOGFONT		g_LogFont = { 0 };
CustomData* pData;// = (CustomData*)GetWindowLongPtr(hwnd, 0);

static CRITICAL_SECTION csWheelLock;
//int nLines = 0;
int		Curx = -1;
int		Cury = -1;
int    LastMoveCury = 0;

int SaveX = 0;
int SaveNetoX = 0;
int SaveCtrlX = 0;

int		nSelStart = 0;
int		nSelEnd = 0;
int		nCurPos = 0;
BOOL	fMouseDown = FALSE;
BOOL	fButtonDown = FALSE;
BOOL	ComboVisible = FALSE;
RECT TextOutRect2;
HWND ghWnd = NULL;
HWND hWndCombo = NULL;
#define XBORDER   10
#define YBORDER	  10
#define MAX_STRING_LEN 100
wchar_t g_szCurrentString[MAX_STRING_LEN] = L"shaul stavi";
wstring str;
CStringW  Gtxt = "hazon Ish";
wstring  Gtxt2 = L"hazon Ish";
//wchar_t * pm; //= L"Hello World";
wstring  pm;
wstring* pPm;

#define printf printf2
int __cdecl printf2(const char* format, ...)
{
    char str[1024];

    va_list argptr;
    va_start(argptr, format);
    int ret = vsnprintf(str, sizeof(str), format, argptr);
    va_end(argptr);

    OutputDebugStringA(str);

    return ret;
}
wstring replaceStr(int nPos, wstring sStr, wstring sSearch, wstring sWith)
{
    nPos = sStr.substr(nPos).find(sSearch);
    //.find(sName);
    if (nPos < 0)
        return sStr;
    else
        return sStr.replace(nPos, sSearch.length(), sWith);
}

wstring sqlFix(wstring sStr)
{
    return L"'" + replaceStr(0, sStr, L"'", L"''") + L"'";
}

void PrintComError(_com_error& e);
void GetRowsX(int StartRowPage);

_variant_t WCToVar(wstring str)
{
    VARIANT vt;
    if (str.length() == 0)
    {
        VariantInit(&vt); // initialize the variant
        vt.vt = VT_NULL;
        return vt;
    }
    else
        return _variant_t(str.c_str());
}

wchar_t* VarToWC2c(_variant_t var)
{
    wchar_t* lWind;
    wstring tmp;
    _bstr_t tmpbst;
    switch (var.vt) {
    case VT_BSTR:
        return (wchar_t*)var.bstrVal;
    case VT_I2:
                return (wchar_t*)var.iVal;
        break;
    case VT_I4:
        return (wchar_t*)var.iVal;
        break;
    case VT_R4:
        return (wchar_t*)var.iVal;
        break;
    case VT_NULL:

        return  (wchar_t*)L"";
        break;

    };

};


wstring VarToWC2(_variant_t var)
{
    wchar_t* lWind;
    wstring tmp;
    _bstr_t tmpbst;
    switch (var.vt) {
    case VT_BSTR:
        tmpbst = _bstr_t(var.bstrVal, false);
        tmp = tmpbst;        
        //tmp = (_bstr_t)var.bstrVal;
        return tmp;
    case VT_I2:
        return to_wstring(var.iVal);
        //        return (wchar_t*)var.iVal;
        break;
    case VT_I4:
        tmp = to_wstring(var.lVal);
        return tmp;
        break;
    case VT_R4:
        break;
    case VT_NULL:

        return  L"";
        break;

    };
    return L"";

};


//wchar_t* VarToWC(_variant_t var)
//{
//    wchar_t* lWind;
//    wstring tmp;
//    switch (var.vt) {
//    case VT_BSTR:
//        return (wchar_t*)var.bstrVal;
//    case VT_I2:
//        return (wchar_t*)var.iVal;
//        break;
//    case VT_I4:
//        tmp = to_wstring(var.lVal);
//        lWind = new wchar_t[tmp.length()];
//        wcscpy(lWind, to_wstring(var.lVal).c_str());
//        return lWind;
//        break;
//    case VT_R4:
//        break;
//    case VT_NULL:
//
//        return  NULL;
//        break;
//
//    };
//
//};

enum rColumnsType
{
    textColumn, comboColumn, CheckBoxColumn
};
int ColCnt243 = 44;

//enum rColumnsRowType
//{
    //RowSql, RowValues
//};
int ColCnt23 = 23;
int ColCnt;
_variant_t TableSource;

int ttt = 1;
class rTable;
class rColumns
{
public:
    int type = textColumn;
    _variant_t Source;
    _variant_t RowSource;
    _variant_t RowBoundNumber = short(0);
    wstring sRowBoundName;
    wstring sRowBoundKey;
    _variant_t RowBoundName;
    int RowBoundfieldType = 0;

    long RowBoundNameArrIndex;
    int RowType = 1;
    int RowArrayIndex;
    //    wchar_t **  ValueCol;
    //    wchar_t ** RowBoundCol;
    
    wstring* ValueCol;
    //wstring* ValueCol;
    wstring* RowBoundCol;
    //wstring* RowBoundCol;
    wstring HeaderCaption;
    _RecordsetPtr pRst;
    int width;
    void getBySqlRowBoundName(_ConnectionPtr pConn);
    void getRowBoundName(_ConnectionPtr pConn);
    bool setRowBoundCol(int rowNum);
    rTable* ParentTable;

};

void rColumns::getBySqlRowBoundName(_ConnectionPtr pConn)
{
    try
    {

        //sRowBoundKey = L"LookupId";
        //sRowBoundName = L"LookupName";
        //RowBoundName = "LookupName";
        //    return;

        pRst.CreateInstance("ADODB.Recordset");
        pRst->Open(RowSource, _variant_t((IDispatch*)pConn, true), adOpenStatic, adLockReadOnly, adCmdText);
        FieldsPtr pFldLoop = NULL;
        pFldLoop = pRst->GetFields();
        sRowBoundKey = ((_variant_t)pFldLoop->GetItem(RowBoundNumber)->GetName()).bstrVal;
        long ii = 0;
        if ((long)RowBoundNumber == 0)
            ii = 1;
        RowBoundName = (_variant_t)pFldLoop->GetItem(ii)->GetName();
        sRowBoundName = ((_variant_t)pFldLoop->GetItem(ii)->GetName()).bstrVal;
        //    RowBoundfieldType= pFldLoop->GetItem(ii)->GetType();
          //     pRst->Close();

    }
    catch (_com_error& e) {
        PrintComError(e);
    }


    //    wstring sRowSource = RowSource.bstrVal;
    //    wstring sTableSource = TableSource.bstrVal;     
    //    wstring sSource = ParentTable->Source.bstrVal;
    //    wstring str = ((wstring)L"select ") + L"t2" + sRowBoundKey + L",t2." + sRowBoundName + L" from (" + sSource + L") t1 left join (" + sRowSource + L") t2 on t1." + sSource + L"=t2" + sRowBoundKey;




        //        pRst->Open(str.c_str(), _variant_t((IDispatch*)pConn, true), adOpenStatic, adLockReadOnly, adCmdText);

                //RowBoundKey.bstrVal +
};

void rColumns::getRowBoundName(_ConnectionPtr pConn)
{
    _variant_t sSql;
    pRst.CreateInstance("ADODB.Recordset");
    pRst->Open(RowSource, _variant_t((IDispatch*)pConn, true), adOpenStatic, adLockReadOnly, adCmdText);
    FieldsPtr pFldLoop = NULL;
    pFldLoop = pRst->GetFields();
    RowBoundName = pFldLoop->GetItem(RowBoundNumber)->GetName();
};

bool rColumns::setRowBoundCol(int rowNum)
{
    pRst->MoveFirst();
    _variant_t tmp;
    wstring str = RowBoundName.bstrVal;
    wstring strValue = RowBoundCol[rowNum];
    if (rowNum == 52)
    {
        int ewr = 1;
    }
    if (RowBoundCol[rowNum].empty()) //== NULL
        return FALSE;


    if (RowBoundfieldType == 202)
        strValue = sqlFix(strValue);// to_wstring(a);    
    str = str + L"=" + strValue;// to_wstring(a);
    pRst->Find((_bstr_t)str.c_str(), 0, adSearchForward);
    if (!pRst->EndOfFile)
    {
        ValueCol[rowNum] = VarToWC2(pRst->GetFields()->GetItem((long)RowBoundNumber)->GetValue());
        return TRUE;
        //            printf("field ' %s'\n",
         //               (char*)((_bstr_t)RowBoundCol[rowNum].c_str()));
    };
    return FALSE;
};
wstring getBeforStr(wstring str, wstring searchFor, wstring* AfterString)
{
    int index = str.find(searchFor);
    *AfterString = str.substr(index, str.length() - index);
    
    return str.substr(0, index != -1 ? index : str.length());
}


class rTable
{
public:
    wstring Source;
    wstring sSourceTable;
    _variant_t fields;
    int ColCnt;
    int ColComboCnt;
    int RecordCount;
    int RowPageCnt;
    int StartRowPage;
    int EndRowPage;
    rColumns* Cols;
    int Widths;
    void InitColumnsArray()
    {


        try {
            
            
            wstring sOrderBy;
            wstring sFrom;
            //wstring strFields = ((wstring)L"select tMain.*");


            //wstring strFields = getBeforStr(Source, L"from", &sFrom);
            //wstring strFrom = getBeforStr(sFrom, L"order by", &sOrderBy);
            //sSourceTable = replaceStr(0, strFrom, L"from", L"");
            //sSourceTable = replaceStr(0, sSourceTable, L" ", L"");
            
            
            
            //          sSourceTable= sSourceTable.ltr
            
            
            wstring sRowTableName;
            //            + ") as tMain";
            int i = 0;
            for (i = 0; i < ColCnt; i++) {
                //Cols[i].ParentTable = this;
                //Cols[i].ValueCol = new wstring[RecordsetPage];
                Cols[i].ValueCol = new wstring[RecordsetPage];
                
                //if (Cols[i].ValueCol[4].capacity() > 7)
                //{
                //    printf("err ' %ld'\n", Cols[i].ValueCol[4].capacity());
                //    int uyu = 1;
                //}


                if (Cols[i].type == comboColumn)
                {
                    Cols[i].getBySqlRowBoundName(pConn);

                    Cols[i].RowBoundCol = new wstring[RecordsetPage];

                  //  sRowTableName = L"t" + to_wstring(i);
                    //strFrom = strFrom + L" left join (" + Cols[i].RowSource.bstrVal + L") as " + sRowTableName + L" on " + sSourceTable + L"." + Cols[i].Source.bstrVal + L"=" + sRowTableName + L"." + Cols[i].sRowBoundKey + L" ";
                    //strFields = strFields + L"," + sRowTableName + L"." + Cols[i].sRowBoundName + L" ";

                }



            };
            //for (int iR = 0; iR < (int)(RecordsetPage); iR++) {
            //    for (int v = 0; v < 5; v++)
            //    {
            //        if (Cols[v].ValueCol[iR].capacity() > 7)
            //        {
            //            printf("err ' %ld'\n", Cols[v].ValueCol[iR].capacity());
            //            int uyu = 1;
            //        }

            //    }
            //}
            
            //////Source = strFields + strFrom + sOrderBy;
            Source = L"SELECT Text1, Text2, Number1, Number2, Id from PhoneNumberList order by Id";

            _CrtDumpMemoryLeaks();
        }
        catch (std::exception& ex)
        {
            printf("\t Error number: \t%s", (LPCSTR)ex.what());

        }
        catch (...) {
            printf("\t Error number..: \t");
        }


        /*   wstring sRowSource = RowSource.bstrVal;
        wstring sTableSource = TableSource.bstrVal;
        wstring sSource = ParentTable->Source.bstrVal;
        wstring str = ((wstring)L"select ") + L"t2" + sRowBoundKey + L",t2." + sRowBoundName + L" from (" + sSource + L") t1 left join (" + sRowSource + L") t2 on t1." + sSource + L"=t2" + sRowBoundKey;*/


    };
};


rTable recTable;
//rColumns::ParentTable = recTable;



SCRIPT_STRING_ANALYSIS GetStringAnalysis(HDC hdc, WCHAR* wstr, UINT wlen)
{
    SCRIPT_CONTROL			scriptControl = { 0 };
    SCRIPT_STATE			scriptState = { 0 };
    SCRIPT_STRING_ANALYSIS	scriptStringAnalysis;

    ScriptStringAnalyse(
        hdc,
        wstr,
        wlen,
        wlen * 2,
        -1,				// Unicode string
        SSA_GLYPHS | SSA_FALLBACK,
        0,				// no clipping
        &scriptControl,
        &scriptState,
        0,
        0,
        0,
        &scriptStringAnalysis
    );

    return scriptStringAnalysis;
}
bool IsKeyPressed(UINT nVirtKey)
{
    return GetKeyState(nVirtKey) < 0 ? true : false;
}

void caretRefresh(HWND hWnd)
{
    return;
    HDC		hdc = GetDC(hWnd);
    SCRIPT_STRING_ANALYSIS ssa;
    //SelectObject(hdc, g_hFont);
    SelectObject(hdc, g_hFont);

    if (nCurPos == 0)
        SetCaretPos(XBORDER, YBORDER / 2);
    else
    {
        LPCWSTR ptr = pm.c_str();
        //    A2CW(a.c_str())
            //g_szCurrentString
        ssa = GetStringAnalysis(hdc, (WCHAR*)ptr, nCurPos);
        //ScriptCPtoX
        const SIZE* psz = ScriptString_pSize(ssa);
        //*snappedToX = psz->cx;
        SetCaretPos(psz->cx + XBORDER, YBORDER / 2);
        ScriptStringFree(&ssa);
    }
    ReleaseDC(hWnd, hdc);

    InvalidateRect(hWnd, 0, 0);
}



rColumns* rBuildings;


void Uniscribe_TextOut(HDC hdc, int xpos, int ypos, int selstart, int selend, wchar_t* ptr, RECT* prc)//, wchar_t* ptr
{
    SCRIPT_STRING_ANALYSIS ssa = GetStringAnalysis(hdc, (WCHAR*)ptr, wcslen(ptr));
    if (selend < selstart)
    {
        int t = selstart;
        selstart = selend;
        selend = t;
    }
    //RECT ROI={1000, 0, 2000, 600};


    //RECT* prc = &ROI;
    ScriptStringOut(
        ssa,
        xpos,
        ypos,
        ETO_CLIPPED,
        prc,
        selstart,
        selend,
        FALSE
    );

    ScriptStringFree(&ssa);
}


void Uniscribe_TextOutCaret(HDC hdc, int xpos, int ypos, int selstart, int selend, wstring ptr, RECT* prc)//, wchar_t* ptr
{
    SCRIPT_STRING_ANALYSIS ssa;
    if (ptr.length() != 0)
        ssa = GetStringAnalysis(hdc, (WCHAR*)ptr.c_str(), ptr.length());
    else
        ssa = GetStringAnalysis(hdc, (WCHAR*)" ", 1);
    if (selend < selstart)
    {
        int t = selstart;
        selstart = selend;
        selend = t;
    }
    //RECT ROI={1000, 0, 2000, 600};

    HideCaret(ghWnd);
    //RECT* prc = &ROI;
    ScriptStringOut(
        ssa,
        xpos,
        ypos,
        ETO_CLIPPED | ETO_OPAQUE,
        prc,
        selstart,
        selend,
        FALSE
    );
    int cx = 0;
    //if (nCurPos != 0)
    {



        //SCRIPT_STRING_ANALYSIS  ssa = GetStringAnalysis(hdc, (WCHAR*)L"abcdשאולabc", 11);
        SCRIPT_STRING_ANALYSIS  ssa = GetStringAnalysis(hdc, (WCHAR*)(*pPm).c_str(), (*pPm).length() + 1);
        int	pX;
        HRESULT r = ScriptStringCPtoX(ssa, nCurPos, FALSE, &pX);
        if (FAILED(r)) pX = -1;
        cx = pX;


        //ssa = GetStringAnalysis(hdc, (WCHAR*)ptr.c_str(), nCurPos);
        //const SIZE* psz = ScriptString_pSize(ssa);
        //cx = psz->cx;



    //    prc->left + SaveCtrlX
    }
    SetCaretPos(prc->left + cx, prc->top + YBORDER / 2);
    ShowCaret(ghWnd);


    ScriptStringFree(&ssa);
}

int filter(unsigned int code, struct _EXCEPTION_POINTERS* ep)
{
    puts("in filter.");
    if (code == EXCEPTION_ACCESS_VIOLATION)
    {
        puts("caught AV as expected.");
        return EXCEPTION_EXECUTE_HANDLER;
    }
    else
    {
        puts("didn't catch AV, unexpected.");
        return EXCEPTION_CONTINUE_SEARCH;
    };
}

void Uniscribe_MouseXToOffset(HDC hdc, int mouseX, int* charpos, int* snappedToX)
{
    int		trailing = 0;
    int		pos;

    LPCWSTR ptr = pm.c_str();//Gtxt;
    //    A2CW(a.c_str())
        //g_szCurrentString
    UINT    a = pm.length();
    if (a == 0)
    {
        *snappedToX = 0;

    }
    else
    {
        //HDC		hdc = GetDC(hwnd);
        SCRIPT_STRING_ANALYSIS ssa;
        SecureZeroMemory(&ssa, sizeof(SCRIPT_STRING_ANALYSIS));
        SelectObject(hdc, g_hFont);
        ssa = GetStringAnalysis(hdc, (WCHAR*)ptr, pm.length());
        //ssa = GetStringAnalysis(hdc, g_szCurrentString, lstrlen(g_szCurrentString));

        ScriptStringXtoCP(ssa, mouseX, &pos, &trailing);
        *charpos = pos + trailing;
        ScriptStringFree(&ssa);
        SecureZeroMemory(&ssa, sizeof(SCRIPT_STRING_ANALYSIS));
        ssa = GetStringAnalysis(hdc, (WCHAR*)ptr, pm.length() + 1);
        //printf("postion %d here", pos);



        int snappedToX2 = 0;
        if (ScriptStringCPtoX(ssa, pos, trailing, &snappedToX2) != S_OK)
        {
            printf(" not ok ");
            const SIZE* psz = ScriptString_pSize(ssa);
            *snappedToX = psz->cx;
        }
        else
        {
            *snappedToX = snappedToX2;
            __try
            {

                ScriptStringFree(&ssa);
                //  ReleaseDC(hwnd, hdc);

            }
            __except (filter(GetExceptionCode(), GetExceptionInformation()))
            {

                // termination code
            }
        }
        //            catch (std::exception& ex) {  // 3
//              printf(ex.what());
  //        }
    }

}
static void PaintBtn(HDC hdcMem, RECT* btnRectOrig, bool fButtonDown)
{
    //RECT btnRect = { 180,180,200,200 };
    RECT  btnRect;
    wchar_t arrow[] = L"▼";

    CopyRect(&btnRect, btnRectOrig);
    if (fButtonDown == TRUE)
    {

        DrawEdge(hdcMem, &btnRect, EDGE_RAISED, BF_RECT | BF_FLAT | BF_ADJUST);
    }
    else
    {
        //OffsetRect(btnRect, 2, 2);
//        btnRect->top -= 2;
  //      btnRect->bottom += 2;
    //    btnRect->left -= 2;
      //  btnRect->right += 2;


        DrawEdge(hdcMem, &btnRect, EDGE_RAISED, BF_RECT | BF_ADJUST);
    }



    FillRect(hdcMem, &btnRect, GetSysColorBrush(COLOR_BTNFACE));

    HFONT hFont, hOldFont;
    hFont = (HFONT)GetStockObject(ANSI_VAR_FONT);
    if (hOldFont = (HFONT)SelectObject(hdcMem, hFont))
    {
        SetBkMode(hdcMem, TRANSPARENT);
        DrawText(hdcMem, arrow, -1, &btnRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdcMem, hOldFont);
    }






}


static void PaintWnd(HWND hwnd)
{
    PAINTSTRUCT ps;
    RECT	rect;
    HDC		hdcMem;
    HBITMAP hbmMem;
    BeginPaint(hwnd, &ps);

    RECT* prcDirty;
    prcDirty = &ps.rcPaint;

    //CustomPaint(pData, ps.hdc, &ps.rcPaint, ps.fErase);



    GetClientRect(hwnd, &rect);
    //    return;
    hdcMem = CreateCompatibleDC(ps.hdc);
    hbmMem = CreateCompatibleBitmap(ps.hdc, rect.right * 2, rect.bottom);
    SelectObject(hdcMem, hbmMem);
    SelectObject(hdcMem, g_hFont);

    //	paint the text
    FillRect(hdcMem, &rect, GetSysColorBrush(COLOR_WINDOW));
    //  rect.left = -rect.right;
  //    FillRect(hdcMem, &rect, (HBRUSH)(GRAY_BRUSH));
      /*    if (rBuildings != 0)
      {
          int uu = (int)(rect.bottom / -g_LogFont.lfHeight) - 1;
          for (int x = 0; x < recTable.ColCnt; x++) {
              for (int y = 0; y < uu; y++) {
                  Uniscribe_TextOut(hdcMem, XBORDER + x * 100, YBORDER - g_LogFont.lfHeight * y, nSelStart, nSelEnd, rBuildings[x].ValueCol[y]);
              }
          }
      }
      */

      //    Uniscribe_TextOut(hdcMem, HEADER_CX + XBORDER , 0, 0, 0, L"Test");
    int ypx = 0;
    int SumWidth = 0;
    int nPosHorz = GetScrollPos(hwnd, SB_HORZ);
    RECT TextOutRect = { 0,0,0,0 };
    int xTextOut = 0;
    int lSelStart = 0;
    int lSelEnd = 0;
    /*
    //    if (pbut->fButtonDown)
    //        DrawEdge(hdc, &rect, EDGE_RAISED, BF_RECT | BF_FLAT | BF_ADJUST);
    //    else
        RECT btnRect = {180,180,200,200};
        DrawEdge(hdcMem, &btnRect, EDGE_RAISED, BF_RECT | BF_ADJUST| EDGE_BUMP);
        wchar_t a11[] = L"▼";
        //DrawText(hdcMem, a11, -1, &btnRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        //TextOut(hdcMem, 10, 50, a11, 1);
        FillRect(hdcMem, &btnRect, GetSysColorBrush(COLOR_BTNFACE));
        HFONT hFont, hOldFont;

        // Retrieve a handle to the variable stock font.
      //  GetStockObject
        hFont = (HFONT)GetStockObject(ANSI_VAR_FONT);
    //    hFont
        // Select the variable stock font into the specified device context.
        if (hOldFont = (HFONT)SelectObject(hdcMem, hFont))
        {
            // Display the text string.
            //SetBkMode(hdcMem, COLOR_BTNFACE);
            SetBkMode(hdcMem, TRANSPARENT);
            //SetTextColor(hdc, RGB(0, 255, 0));
            DrawText(hdcMem, a11, -1, &btnRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            //DrawText(hdc, "...", 3, prect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            //TextOut(hdcMem, 185, 185, a11, 1);

            // Restore the original font.
            SelectObject(hdcMem, hOldFont);
        }

        // fill the inside of the button

        */


        //printf("Last name is ' %ld'\n", nPosHorz);
    if (rBuildings != 0)
    {
        //header





        ypx += -g_LogFont.lfHeight;

        for (int x = 0; x < recTable.ColCnt; x++) {

            xTextOut = HEADER_CX + XBORDER + SumWidth - nPosHorz;
            TextOutRect.left = xTextOut;
            TextOutRect.right = TextOutRect.left + rBuildings[x].width;
            TextOutRect.bottom = -g_LogFont.lfHeight;
            Uniscribe_TextOut(hdcMem, xTextOut, 0, 0, 0, (wchar_t *)(rBuildings[x].HeaderCaption.c_str()), &TextOutRect);
            SumWidth += rBuildings[x].width;
        }

        //printf("Last name is ' %ld'\n", GetScrollPos(hwnd, SB_VERT));
//        for (int i = GetScrollPos(hwnd, SB_VERT); i < nLines; i++) {
        //for (int i = max(GetScrollPos(hwnd, SB_VERT) - 10, recTable.StartRowPage); i < GetScrollPos(hwnd, SB_VERT) + gPage; i++) {
        if (GetScrollPos(hwnd, SB_VERT) < recTable.StartRowPage)
        {
            int dd = 0;
        }
        for (int i = GetScrollPos(hwnd, SB_VERT); i < GetScrollPos(hwnd, SB_VERT) + gPage; i++) {

            SumWidth = 0;


            for (int x = 0; x < recTable.ColCnt; x++) {
                xTextOut = HEADER_CX + XBORDER + SumWidth - nPosHorz;
                TextOutRect.top = ypx;
                TextOutRect.left = xTextOut;
                TextOutRect.right = TextOutRect.left + rBuildings[x].width;
                TextOutRect.bottom = ypx + -g_LogFont.lfHeight;
                if (Curx == x && Cury == (i))
                {
                    lSelStart = nSelStart;
                    lSelEnd = nSelEnd;
                }
                else
                {
                    lSelStart = 0;
                    lSelEnd = 0;
                }
                if (rBuildings[x].type != comboColumn)
                {
                    // if (i==340)
                    // {
                     //    lSelStart = 1;
                     //    lSelEnd = 3;
                    // }

                    Uniscribe_TextOut(hdcMem, xTextOut, ypx, lSelStart, lSelEnd, (wchar_t*)rBuildings[x].ValueCol[(i - recTable.StartRowPage)].c_str(), &TextOutRect);
                }
                else
                {
                    //RowBoundCol
                    Uniscribe_TextOut(hdcMem, xTextOut, ypx, lSelStart, lSelEnd, (wchar_t*)rBuildings[x].RowBoundCol[(i - recTable.StartRowPage)].c_str(), &TextOutRect);
                    TextOutRect.left = TextOutRect.right - 20;
                    PaintBtn(hdcMem, &TextOutRect, FALSE);
                }
                //RECT btnRect = { 180,180,200,200 };


                SumWidth += rBuildings[x].width;
            }
            ypx += -g_LogFont.lfHeight;
        }
    }


    //FillRect(ps.hdc, &ps.rcPaint, (HBRUSH)(WHITE_BRUSH));
    //rect.left = 0;
    //rect.right= recTable.Widths* 2;


    BitBlt(
        ps.hdc, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);
    RECT a = {};
    a.top = 0;
    a.left = -5000;
    a.right = 0;
    a.bottom = 5000;
    //FillRect(ps.hdc, &a, (HBRUSH)(WHITE_BRUSH));
    DeleteObject(hbmMem);
    DeleteDC(hdcMem);

    EndPaint(hwnd, &ps);
}

//void MouseDown(HWND hwnd, int x, int y)
//{
//    //pm = L"Text2";
//    HDC		hdc = GetDC(hwnd);
//    Uniscribe_MouseXToOffset(hdc, x - XBORDER - HEADER_CX, &nCurPos, &x);
//
//    nSelStart = nCurPos;
//    nSelEnd = nCurPos;
//
//    InvalidateRect(hwnd, 0, 0);
//    //SetCaretPos(x + XBORDER+ HEADER_CX, YBORDER / 2);
//
//    fMouseDown = TRUE;
//    SetCapture(hwnd);
//    ReleaseDC(hwnd, hdc);
//    //PostMessage(GetParent(hwnd), WM_USER, 0, 0);
//}

void MouseMove(HWND hwnd, int x, int y)
{
    if (fMouseDown)
    {
        HDC		hdc = GetDC(hwnd);
        Uniscribe_MouseXToOffset(hdc, x - SaveX, &nCurPos, &SaveCtrlX);

        nSelEnd = nCurPos;

        InvalidateRect(hwnd, 0, 0);
        SetCaretPos(SaveX + SaveCtrlX, (Cury - GetScrollPos(pData->hwnd, SB_VERT) + 1) * (-g_LogFont.lfHeight) + YBORDER / 2);
        ReleaseDC(hwnd, hdc);
        //-GetScrollPos(pData->hwnd, SB_HORZ)
        //      SetCaretPos(x + XBORDER, YBORDER / 2);

//        PostMessage(GetParent(hwnd), WM_USER, 0, 0);
    }
}

void MouseUp(HWND hwnd, int x, int y)
{
    ReleaseCapture();
    fMouseDown = FALSE;
}

void OnSetFocus(HWND hwnd)
{
    //CreateCaret(hwnd, NULL, 2, 20);


    //   HDC hdc = GetDC(hwnd);
  //  TEXTMETRIC tm;
    //SelectObject(hdc, g_hFont);
    //GetTextMetrics(hdc, &tm);
//    int sdd = tm.tmHeight + tm.tmExternalLeading;
    CreateCaret(hwnd, NULL, 2, -g_LogFont.lfHeight);
    SetCaretPos(-100, -100);
    ShowCaret(hwnd);

    //        CreateCaret(hwnd, NULL, 2, tm.tmHeight + tm.tmExternalLeading);



// ReleaseDC(hwnd, hdc);
//        SetCaretPos(-500, -500);
  //      ShowCaret(hwnd);
    //caretRefresh(hwnd);





    //    CreateCaret(hwnd, (HBITMAP)NULL, 2, 60);

    // Adjust the caret position, in client coordinates. 
    //SetCaretPos(500, 500);

    // Display the caret. 
    //ShowCaret(hwnd);





}


void
WheelInitialize(void)
{
    InitializeCriticalSection(&csWheelLock);
}

void
WheelUninitialize(void)
{
    DeleteCriticalSection(&csWheelLock);
}



// Helper function for calculation of scrolling lines for provided mouse wheel
// delta value. This function is quite generic and can be used/shared with
// many controls.
int
WheelScrollLines(HWND hwnd, int iDelta, UINT nPage, BOOL isVertical)
{
    // We accumulate the wheel_delta until there is enough to scroll for
    // at least a single line. This improves the feel for strange values
    // of SPI_GETWHEELSCROLLLINES and for some mouses.
    static HWND hwndCurrent = NULL;         // HWND we accumulate the delta for.
    static int iAccumulator[2] = { 0, 0 };  // The accumulated value (vert. and horiz.).
    static DWORD dwLastActivity[2] = { 0, 0 };

    UINT uSysParam;
    UINT uLinesPerWHEELDELTA;   // Scrolling speed (how much to scroll per WHEEL_DELTA).
    int iLines;                 // How much to scroll for currently accumulated value.
    int iDirIndex = (isVertical ? 0 : 1);  // The index into iAccumulator[].
    DWORD dwNow;

    dwNow = GetTickCount();

    // Even when page is below one line, we still want to scroll at least a little.
    if (nPage < 1)
        nPage = 1;

    // Ask the system for scrolling speed. 
    uSysParam = (isVertical ? SPI_GETWHEELSCROLLLINES : SPI_GETWHEELSCROLLCHARS);
    if (!SystemParametersInfo(uSysParam, 0, &uLinesPerWHEELDELTA, 0))
        uLinesPerWHEELDELTA = 3;  // default when SystemParametersInfo() fails.
    if (uSysParam == WHEEL_PAGESCROLL) {
        // System tells to scroll over whole pages.
        uLinesPerWHEELDELTA = nPage;
    }
    if (uLinesPerWHEELDELTA > nPage) {
        // Slow down if page is too small. We don't want to scroll over multiple
        // pages at once.
        uLinesPerWHEELDELTA = nPage;
    }

    EnterCriticalSection(&csWheelLock);

    // In some cases, we do want to reset the accumulated value(s).
    if (hwnd != hwndCurrent) {
        // Do not carry accumulated values between different HWNDs.
        hwndCurrent = hwnd;
        iAccumulator[0] = 0;
        iAccumulator[1] = 0;
    }
    else if (dwNow - dwLastActivity[iDirIndex] > GetDoubleClickTime() * 2) {
        // Reset the accumulator if there was a long time of wheel inactivity.
        iAccumulator[iDirIndex] = 0;
    }
    else if ((iAccumulator[iDirIndex] > 0) == (iDelta < 0)) {
        // Reset the accumulator if scrolling direction has been reversed.
        iAccumulator[iDirIndex] = 0;
    }

    // Accumulate the delta.
    iAccumulator[iDirIndex] += iDelta;

    // Compute the lines to scroll.
    iLines = (iAccumulator[iDirIndex] * (int)uLinesPerWHEELDELTA) / WHEEL_DELTA;

    // Decrease the accumulator for the consumed amount.
    // (Corresponds to the remainder of the integer divide above.)
    iAccumulator[iDirIndex] -= (iLines * WHEEL_DELTA) / (int)uLinesPerWHEELDELTA;

    dwLastActivity[iDirIndex] = dwNow;
    LeaveCriticalSection(&csWheelLock);

    // Note that for vertical wheel, Windows provides the delta with opposite
    // sign. Hence the minus.
    return (isVertical ? -iLines : iLines);
}


// Handle WM_PAINT message.

// Perform the scrolling to the new location.
// (Ensures the newPos is in the allowed range between nMin and nMax so all 
// callers can be simplified in this regard.)
static void
CustomSetVScrollPos(CustomData* pData, int nPos, BOOL isVertical)
{
    int nOldPos;
    int dx, dy;

    nOldPos = GetScrollPos(pData->hwnd, (isVertical ? SB_VERT : SB_HORZ));

    // Setup and refresh the toolbar:
    SetScrollPos(pData->hwnd, (isVertical ? SB_VERT : SB_HORZ), nPos, TRUE);

    // Ensure the new pos is in the allowed range (between nin and nMax):
    nPos = GetScrollPos(pData->hwnd, (isVertical ? SB_VERT : SB_HORZ));
    int y = 0;
    if ((nPos > recTable.EndRowPage - (gPage - 1)) && isVertical == SB_VERT)
    {
        GetRowsX(nPos);
        InvalidateRect(pData->hwnd, 0, 0);
        y++;
    }

    if ((nPos < recTable.StartRowPage) && isVertical == SB_VERT)
    {
        GetRowsX((nPos - RecordsetPage + (gPage) <= 0 ? 0 : nPos - RecordsetPage + (gPage)));
        InvalidateRect(pData->hwnd, 0, 0);
        y++;
    }

    if (y == 2)
    {
        int rr = 0;
    }
    //    InvalidateRect(pData->hwnd, 0, 0);
      //  return;
        // Refresh client area:
    RECT rcBody;

    GetClientRect(pData->hwnd, &rcBody);
    //rcBody.top = pData->cyFont;

    if (isVertical) {
        dx = 0;
        dy = (nOldPos - nPos) * pData->cyFont;
        rcBody.top = pData->cyFont;




        if ((Cury - nPos + 1) <= 0)
        {
            SetCaretPos(SaveNetoX + SaveCtrlX - GetScrollPos(pData->hwnd, SB_HORZ), -2 * (-g_LogFont.lfHeight) + YBORDER / 2);
        }
        else
            SetCaretPos(SaveNetoX + SaveCtrlX - GetScrollPos(pData->hwnd, SB_HORZ), (Cury - nPos + 1) * (-g_LogFont.lfHeight) + YBORDER / 2);

        //+ GetScrollPos(pData->hwnd, SB_HORZ)
    }
    else {
        dx = nOldPos - nPos;
        dy = 0;
        rcBody.left = HEADER_CX;

        if ((SaveX - nPos) <= 0)
            SetCaretPos(SaveNetoX + SaveCtrlX - 1000, (Cury - GetScrollPos(pData->hwnd, SB_VERT) + 1) * (-g_LogFont.lfHeight) + YBORDER / 2);
        else
            SetCaretPos(SaveNetoX + SaveCtrlX - nPos, (Cury - GetScrollPos(pData->hwnd, SB_VERT) + 1) * (-g_LogFont.lfHeight) + YBORDER / 2);



        //        if ((Cury - nPos + 1) <= 0)
          //      {
            //        SetCaretPos(SaveX + SaveCtrlX, -2 * (-g_LogFont.lfHeight) + YBORDER / 2);
              //  }
                //else
                  //  SetCaretPos(SaveX + SaveCtrlX, (Cury - nPos + 1) * (-g_LogFont.lfHeight) + YBORDER / 2);

    }

    //        InvalidateRect(pData->hwnd, 0, 0);
      //      return;


        //SW_ERASE |SW_INVALIDATE

    ScrollWindowEx(pData->hwnd, dx, dy,
        &rcBody, &rcBody, NULL, NULL, SW_INVALIDATE);
    //InvalidateRect(pData->hwnd, 0, 0);
    //
}

// Lets distinguish "real nPage" and logiucal "nPage". 
// The former is the value descrbing the state of scrollbar and
// stored internally. We can get it with GetScrollInfo().
//
// The latter is how much we really want to scroll when scrolling
// up or down for a page.
static int
CustomLogicalPageHoz(int nPage)
{
    if (nPage > 100) {
        // For larger pages, it is better if there is a little overlap
        // so user does not get lost.
        return nPage - SCROLL_STEP;
    }

    if (nPage < SCROLL_STEP) {
        // Even if control is so low it does not even have space for 
        // a single line, we still want to make scroll at least a little.
        return SCROLL_STEP;
    }

    // In other cases, lets respect the real value.
    return nPage;
}

static int
CustomLogicalPage(int nPage)
{
    if (nPage > 3) {
        // For larger pages, it is better if there is a little overlap
        // so user does not get lost.
        return nPage - 1;
    }

    if (nPage < 1) {
        // Even if control is so low it does not even have space for 
        // a single line, we still want to make scroll at least a little.
        return 1;
    }

    // In other cases, lets respect the real value.
    return nPage;
}

// Handles WM_VSCROLL message.
static void
CustomVScroll(CustomData* pData, int iWhat, BOOL isVertical)
{
    int nPos;
    SCROLLINFO si;

    si.cbSize = sizeof(SCROLLINFO);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS | SIF_TRACKPOS;
    GetScrollInfo(pData->hwnd, (isVertical ? SB_VERT : SB_HORZ), &si);

    switch (iWhat) {
    case SB_TOP:            nPos = si.nMin; break;
    case SB_BOTTOM:         nPos = si.nMax; break;
    case SB_LINEUP:         nPos = si.nPos - (isVertical ? 1 : SCROLL_STEP); break;
    case SB_LINEDOWN:       nPos = si.nPos + (isVertical ? 1 : SCROLL_STEP); break;
    case SB_PAGEUP:
        nPos = si.nPos - (isVertical ? CustomLogicalPage(si.nPage) : CustomLogicalPageHoz(si.nPage)); break;
    case SB_PAGEDOWN:
        nPos = si.nPos + (isVertical ? CustomLogicalPage(si.nPage) : CustomLogicalPageHoz(si.nPage)); break;
    case SB_THUMBTRACK:     nPos = si.nTrackPos; break;
    default:
    case SB_THUMBPOSITION:  nPos = si.nPos; break;
    }

    CustomSetVScrollPos(pData, nPos, isVertical);
}

static void refreshCaret()
{
    SaveCtrlX = 0;
    HDC hdc = GetDC(ghWnd);
    SelectObject(hdc, g_hFont);
    //    if (nCurPos != 0)
    {
        //            SecureZeroMemory(&ssa, sizeof(SCRIPT_STRING_ANALYSIS));
        SCRIPT_STRING_ANALYSIS  ssa = GetStringAnalysis(hdc, (WCHAR*)(*pPm).c_str(), (*pPm).length() + 1);
        int	pX;
        HRESULT r = ScriptStringCPtoX(ssa, nCurPos, FALSE, &pX);
        if (FAILED(r)) pX = -1;
        SaveCtrlX = pX;
        //int snappedToX2 = 0;
        //if (ScriptStringCPtoX(ssa, nCurPos, 0, &snappedToX2) != S_OK)
        //{
        //    const SIZE* psz = ScriptString_pSize(ssa);
        //    SaveCtrlX = psz->cx;
        //}
        //else
        //    SaveCtrlX = snappedToX2;
    }
    InvalidateRect(ghWnd, 0, 0);
    SetCaretPos(SaveNetoX - GetScrollPos(ghWnd, SB_HORZ) + SaveCtrlX, (Cury - GetScrollPos(ghWnd, SB_VERT) + 1) * (-g_LogFont.lfHeight) + YBORDER / 2);
    ReleaseDC(ghWnd, hdc);
}


// Handle WM_KEYDOWN message.
static void
CustomKeyDown(CustomData* pData, UINT vkCode)
{
    BOOL isShiftPressed = (GetKeyState(VK_SHIFT) & 0x8000);
    switch (vkCode) {
    case VK_HOME:   CustomVScroll(pData, SB_TOP, !isShiftPressed); break;
    case VK_END:    CustomVScroll(pData, SB_BOTTOM, !isShiftPressed); break;
    case VK_UP:     CustomVScroll(pData, SB_LINEUP, !isShiftPressed); break;
    case VK_DOWN:   CustomVScroll(pData, SB_LINEDOWN, !isShiftPressed); break;
    case VK_PRIOR:  CustomVScroll(pData, SB_PAGEUP, TRUE); break;
    case VK_NEXT:   CustomVScroll(pData, SB_PAGEDOWN, TRUE); break;
    case VK_DELETE:
        if ((*pPm).length() > 0)
        {
            if (nCurPos <= (*pPm).length())
            {
                if (nSelStart != nSelEnd)
                {
                    if (nSelStart > nSelEnd)
                    {
                        int tmp = nSelStart;
                        nSelStart = nSelEnd;
                        nSelEnd = tmp;
                    }
                    (*pPm) = (*pPm).substr(0, nSelStart) + (*pPm).substr(nSelEnd, (*pPm).length() - nSelEnd);
                    if (nCurPos == nSelEnd)
                        nCurPos = nCurPos - (nSelEnd - nSelStart);
                    nSelStart = 0;
                    nSelEnd = 0;
                    refreshCaret();
                }
                else
                {
                    (*pPm) = (*pPm).substr(0, nCurPos) + (*pPm).substr(nCurPos + 1, (*pPm).length() - nCurPos - 1);
                }

                ///caretRefresh(hWnd);

            }
            InvalidateRect(ghWnd, 0, 0);
        };
        break;

    case VK_LEFT:

        if (nCurPos > 0)
        {
            nCurPos = nCurPos - 1;
            if (isShiftPressed)
            {

                if (nSelStart == nSelEnd && nSelStart == 0)
                {
                    //nSelStart = nCurPos;
                   // nSelEnd = nCurPos + 1;
                    nCurPos = 0;
                }
                else
                {
                    if (nSelStart < nSelEnd && nCurPos + 1 == nSelEnd)
                    {
                        //nSelStart--;
                        nSelEnd--;
                    }
                    else
                        nSelStart--;
                }
            }
            else
            {
                nSelStart = nCurPos;
                nSelEnd = nCurPos;
            }
        }
        refreshCaret();
        break;
        //CustomVScroll(pData, SB_LINELEFT, FALSE); break;
    case VK_RIGHT:
        if ((*pPm).length() > nCurPos)
        {
            nCurPos = nCurPos + 1;
            if (isShiftPressed)
            {

                if (nSelStart == nSelEnd && nSelStart == 0)
                {
                    nSelStart = nCurPos - 1;
                    nSelEnd = nCurPos;
                }
                else
                {
                    if (nSelStart <= nSelEnd && nCurPos - 1 == nSelEnd)
                    {
                        nSelEnd++;
                    }
                    else
                        nSelStart++;
                }
            }
            else
            {
                nSelStart = nCurPos;
                nSelEnd = nCurPos;
            }

        }
        refreshCaret();
        //        CustomVScroll(pData, SB_LINERIGHT, FALSE); 
        break;
    }
}

// Handle WM_MOUSEWHEEL message.
static void
CustomMouseWheel(CustomData* pData, int iDelta)
{
    SCROLLINFO si;
    int iLines;

    si.cbSize = sizeof(SCROLLINFO);
    si.fMask = SIF_PAGE | SIF_POS;
    GetScrollInfo(pData->hwnd, SB_VERT, &si);

    // Compute how many lines to scroll.
    iLines = WheelScrollLines(pData->hwnd, iDelta,
        CustomLogicalPage(si.nPage), TRUE);

    // Scroll to the desired location.
    CustomSetVScrollPos(pData, si.nPos + iLines, TRUE);
}
inline void TESTHR(HRESULT x) { if FAILED(x) _com_issue_error(x); };

bool GetRowsOK(_RecordsetPtr pRstTemp, int intNumber, _variant_t& avarData, long StartRowPage);
void PrintProviderError(_ConnectionPtr pConnection);

void InitTables()
{
    recTable.ColCnt = 4;
    recTable.Source = L"SELECT Text1, Text2, Number1, Number2, Id from PhoneNumberList order by Id";
    rBuildings = new rColumns[recTable.ColCnt];


    //rColumns::ParentTable->Source = "SELECT Text1, Text2, Number1, Number2 FROM PhoneNumberList ORDER BY Id";

//        rBuildings[0].ParentTable= recTable;
    rBuildings[0].Source = "Text2";
    rBuildings[1].Source = "Text1";
    rBuildings[2].Source = "Number1";
    rBuildings[3].Source = "Number2";
    rBuildings[0].HeaderCaption = L"Text2";
    rBuildings[1].HeaderCaption = L"Text1";
//    rBuildings[2].type = comboColumn;
    rBuildings[2].RowSource = L"Select LookupId,LookupName from LookupTable";
    rBuildings[2].HeaderCaption = L"Number1";
    rBuildings[3].HeaderCaption = L"Number2";
    recTable.Cols = rBuildings;

    recTable.InitColumnsArray();
    LPSAFEARRAY m_pArray;
    SAFEARRAYBOUND rgsabound[1];	// Safe Array boundaries;
    recTable.fields = vtMissing;			// Parameter - column filter;
    recTable.fields.vt = VT_ARRAY | VT_VARIANT;	// Set parameter to combined type (array of variants);

    for (long i = 0L; i < recTable.ColCnt; i++) {
        if (rBuildings[i].type == comboColumn) recTable.ColComboCnt++;
    }


    rgsabound[0].lLbound = 0;		// Low bound of the dimension is 0;
    rgsabound[0].cElements = long(recTable.ColCnt + recTable.ColComboCnt);	// Number of elements in the array;
    m_pArray = ::SafeArrayCreate(VT_VARIANT, 1, rgsabound);	// Create Safe Array;
    long tmp;
    for (long i = 0L; i < recTable.ColCnt; i++) {
        ::SafeArrayPutElement(m_pArray, &i, &rBuildings[i].Source);	// Put string into array;
        rBuildings[i].width = 500;
        recTable.Widths = recTable.Widths + rBuildings[i].width;
    }
    long g = 0;
    for (long i = 0L; i < recTable.ColCnt; i++) {
        if (rBuildings[i].type == comboColumn)
        {
            tmp = g + (long)recTable.ColCnt;
            rBuildings[i].RowBoundNameArrIndex = tmp;
            ::SafeArrayPutElement(m_pArray, &tmp, &rBuildings[i].RowBoundName);	// Put string into array;
            g++;
        }
    }

    recTable.fields.parray = m_pArray;		// Set the array pointer field;

}

// Reads the SQL Server instance and database from GridControlSql.ini.
// The file is looked for next to the .exe, then in the current folder.
// If it is missing, .\SQLEXPRESS and GridDB are used.
std::wstring GetConnectionString()
{
    wchar_t exePath[MAX_PATH] = L"";
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    std::wstring dir(exePath);
    size_t slash = dir.find_last_of(L"\\/");
    if (slash != std::wstring::npos) dir = dir.substr(0, slash + 1);

    std::wstring ini = dir + L"GridControlSql.ini";
    if (GetFileAttributesW(ini.c_str()) == INVALID_FILE_ATTRIBUTES)
    {
        wchar_t curDir[MAX_PATH] = L"";
        GetCurrentDirectoryW(MAX_PATH, curDir);
        ini = std::wstring(curDir) + L"\\GridControlSql.ini";
    }

    wchar_t server[256] = L"";
    wchar_t database[256] = L"";
    GetPrivateProfileStringW(L"Database", L"Server", L".\\SQLEXPRESS", server, 256, ini.c_str());
    GetPrivateProfileStringW(L"Database", L"Name", L"GridDB", database, 256, ini.c_str());

    return std::wstring(L"Provider='sqloledb'; Data Source='") + server +
        L"'; Initial Catalog='" + database + L"'; Integrated Security='SSPI';";
}

void OpenConnection()
{
    HRESULT hr = S_OK;
    _bstr_t strCnn(GetConnectionString().c_str());
    try {
        HRESULT hr = S_OK;
        TESTHR(pConn.CreateInstance(__uuidof(Connection)));
        pConn->Open(strCnn, "", "", adConnectUnspecified);
    }
    catch (_com_error& e) {
        _variant_t vtConnect = pRstEmployees->GetActiveConnection();
        switch (vtConnect.vt) {
        case VT_BSTR:
            PrintComError(e);
            break;
        case VT_DISPATCH:
            PrintProviderError(vtConnect);
            break;
        default:
            printf("Errors occured.");
            break;
        }
    }

}


void OpenRecordSet()
{
    HRESULT hr = S_OK;
    _bstr_t strCnn(GetConnectionString().c_str());
    try {
        HRESULT hr = S_OK;
        TESTHR(pRstEmployees.CreateInstance(__uuidof(Recordset)));

        //TableSource = "SELECT Text1, Text2, Number1, Number2,t2.LookupId FROM dbo.PhoneNumberList LEFT OUTER JOIN dbo.LookupTable AS t2 ON dbo.PhoneNumberList.Number1 = t2.LookupId ORDER BY Id";
        //        TableSource = "SELECT Text1, Text2, Number1, Number2 FROM PhoneNumberList ORDER BY Id";


        pRstEmployees->Open(recTable.Source.c_str(), _variant_t((IDispatch*)pConn, true),
            adOpenStatic, adLockOptimistic, adCmdText);

        //        pRstEmployees->Open(TableSource, _variant_t((IDispatch*)pConn, true),
          //          adOpenStatic, adLockOptimistic, adCmdText);

        recTable.RecordCount = pRstEmployees->RecordCount;
        SetScrollRange(ghWnd, SB_VERT, 0, recTable.RecordCount - 1, FALSE);
    }
    catch (_com_error& e) {
        _variant_t vtConnect = pRstEmployees->GetActiveConnection();
        switch (vtConnect.vt) {
        case VT_BSTR:
            PrintComError(e);
            break;
        case VT_DISPATCH:
            PrintProviderError(vtConnect);
            break;
        default:
            printf("Errors occured.");
            break;
        }
    }

}



void GetRowsX(int StartRowPage) {
    HRESULT hr = S_OK;
    unsigned int  dw1 = GetTickCount();
    unsigned int dw2;


    try {
        HRESULT hr = S_OK;
        int intLines = 0;
        int intRows = 400;
        _variant_t avarRecords;

        long xx = 0;




        //        printf("Field is '%s %s'\n",
  //          (char*)((_bstr_t)pRstEmployees->GetFields()->GetItem(xx)->GetValue()),
    //        (char*)((_bstr_t)pRstEmployees->Fields->Item["Text2"]->Value));
        long vv = 0; //(long)StartRowPage;
        pRstEmployees->AbsolutePosition = (PositionEnum)(StartRowPage + 1);
        if (GetRowsOK(pRstEmployees, RecordsetPage, avarRecords, vv)) {
            long lUbound;
            dw2 = GetTickCount();
            printf("\nPart one Time difference is %i\n", (dw2 - dw1));

            HRESULT hr = SafeArrayGetUBound(avarRecords.parray, 2, &lUbound);

            if (hr == 0) {
                if (RecordsetPage > lUbound + 1) {
                    printf("\n(Not enough records in Recordset to retrieve %d rows)\n", RecordsetPage);
                }
            }
            // printf("%d record(s) found.\n", lUbound + 1);
            recTable.StartRowPage = StartRowPage;
            recTable.EndRowPage = recTable.StartRowPage + (int)(lUbound);
            //                nLines = recTable.RecordCount;// recTable.RowPageCnt;
              //              SetScrollRange(ghWnd, SB_VERT, 0, nLines - 1, FALSE);

                            //for (int iR = 0; iR < (int)(lUbound)+1; iR++) {
                            //    for (int v = 0; v < 5; v++)
                            //    {
                            //      //  if (rBuildings[v].ValueCol[iR].capacity() > 7)
                            //        {
                            //            printf("err ' %ld'\n", rBuildings[v].ValueCol[iR].capacity());
                            //            int uyu = 1;
                            //        }

                            //    }
                            //}

            
            for (int intRecords = 0; intRecords < (int)(lUbound)+1; intRecords++) {
                long rgIndices[2];
                rgIndices[0] = 0;
                rgIndices[1] = intRecords;
                _variant_t result;
                for (int intColumns = 0; intColumns < recTable.ColCnt; intColumns++) {
                         //if (rBuildings[intColumns].ValueCol[intRecords].capacity() >400)
                         //{
                         //    printf("err ' %ld'\n", rBuildings[intColumns].ValueCol[intRecords].capacity());
                         //    int uyu = 1;
                         //}


                    rgIndices[0] = intColumns;
                    hr = SafeArrayGetElement(avarRecords.parray, rgIndices, &result);
                    if (intColumns == 2 && intRecords == 3)
                    {
                        int rt = 1;
                    }
                    //wchar_t* aa = VarToWC(result);
//                        if (result.vt == VT_NULL)
  //                      {
    //                        int yty = 1;
      //                  }
                    if (intColumns == 0 && intRecords == 3)
                    {
                        int yty = 1;

                    }
                    //if (rBuildings[intColumns].ValueCol[intRecords].capacity() > 7)
                    //{
                    //    printf("err ' %ld'\n", rBuildings[intColumns].ValueCol[intRecords].capacity());
                    //    int uyu = 1;
                    //}

                    //(_bstr_t)
//                    wstring tmp;
//                    const wchar_t* newStr;
//                    switch (result.vt) {
//                    case VT_BSTR:
//                        //tmp= result.bstrVal;
//                        rBuildings[intColumns].ValueCol[intRecords] = wstring(result.bstrVal, SysStringLen(result.bstrVal));
////                        rBuildings[intColumns].ValueCol[intRecords] = _bstr_t(result.bstrVal, false);
//                        break;
//                    case VT_I2:
//                        rBuildings[intColumns].ValueCol[intRecords]= to_wstring(result.iVal);
//                        //        return (wchar_t*)var.iVal;
//                        break;
//                    case VT_I4:
//                        rBuildings[intColumns].ValueCol[intRecords] = to_wstring(result.lVal);
//                        break;
//                    case VT_R4:
//                        break;
//                    case VT_NULL:
//
//                        rBuildings[intColumns].ValueCol[intRecords]= L"";
//                        break;
//                    }
                    //shaul

                    rBuildings[intColumns].ValueCol[intRecords] = VarToWC2(result);//aa;//*VarToWC(result);
                    if (rBuildings[intColumns].type == comboColumn)
                    {
                        if (intRecords == 0)
                        {

                            //                                    rBuildings[intColumns].getBySqlRowBoundName(pConn);
                                                                //rBuildings[intColumns].getRowBoundName(pConn);
                        }
                    }
                    //if (rBuildings[intColumns].ValueCol[intRecords].capacity() > 400)
                    //{
                        //int oo = 1;
                    //}
                    if (hr == 0 && !rBuildings[intColumns].ValueCol[intRecords].empty()) //!= NULL
                    {
                        if (rBuildings[intColumns].type == comboColumn)
                        {

                            rgIndices[0] = rBuildings[intColumns].RowBoundNameArrIndex;// intColumns + recTable.ColCnt;
                            hr = SafeArrayGetElement(avarRecords.parray, rgIndices, &result);
                            rBuildings[intColumns].RowBoundCol[intRecords] = VarToWC2(result);
                            //rBuildings[intColumns].setRowBoundCol(intRecords);
                        }
                    }
                    if (rBuildings[intColumns].type == comboColumn)
                    {
                        if (intRecords == lUbound)
                        {
                            //rBuildings[intColumns].pRst->Close();
                        }
                    }
                }
            }
            pm = rBuildings[0].ValueCol[0];
            pPm = &rBuildings[0].ValueCol[0];
            //printf("\n");
        }
        else {
            printf("GetRows failed--retry?\n");
            char chKey;
            pRstEmployees->Requery(adOptionUnspecified);
        }
        pRstEmployees->AbsolutePosition = (PositionEnum)(StartRowPage + 1);
        //pRstEmployees->MoveFirst();
    }
    catch (_com_error& e) {
        _variant_t vtConnect = pRstEmployees->GetActiveConnection();
        switch (vtConnect.vt) {
        case VT_BSTR:
            PrintComError(e);
            break;
        case VT_DISPATCH:
            PrintProviderError(vtConnect);
            break;
        default:
            printf("Errors occured.");
            break;
        }
    }
    if (pRstEmployees)
        if (pRstEmployees->State == adStateOpen)
        {
            //     pRstEmployees->Close();
              //   pConn->Close();
        }

    unsigned int dw3 = GetTickCount();
    printf("\npart Two Time difference is %i\n", (dw3 - dw2));


}

bool GetRowsOK(_RecordsetPtr pRstTemp, int intNumber, _variant_t& avarData, long StartRowPage) {


    try {

        avarData = pRstTemp->GetRows(intNumber, StartRowPage, recTable.fields);


    }
    catch (_com_error& e) {
        _variant_t vtConnect = pRstEmployees->GetActiveConnection();
        switch (vtConnect.vt) {
        case VT_BSTR:
            PrintComError(e);
            break;
        case VT_DISPATCH:
            PrintProviderError(vtConnect);
            break;
        default:
            printf("Errors occured.");
            break;
        }
    }




    //Do something 
//    cout << "Time difference is " << (dw2 - dw1) << " milliSeconds" << endl;

    long lUbound;
    HRESULT hr = SafeArrayGetUBound(avarData.parray, 2, &lUbound);
    if (hr == 0) {
        if (pRstTemp->EndOfFile)
        {

            int ii = 0;

        }
        if ((intNumber > lUbound + 1) && (!(pRstTemp->EndOfFile)))
            return false;
        else
            return true;
    }
    else {
        printf("\nUnable to Get the Array's Upper Bound\n");
        return false;
    }
}

void PrintProviderError(_ConnectionPtr pConnection) {
    // Print Provider Errors from Connection object.  
    // pErr is a record object in the Connection's Error collection.  
    ErrorPtr pErr = NULL;

    if ((pConnection->Errors->Count) > 0) {
        long nCount = pConnection->Errors->Count;
        // Collection ranges from 0 to nCount -1.  
        for (long i = 0; i < nCount; i++) {
            pErr = pConnection->Errors->GetItem(i);
            printf("\t Error number: %x\t%s", pErr->Number, (LPCSTR)pErr->Description);
        }
    }
}

void PrintComError(_com_error& e) {
    _bstr_t bstrSource(e.Source());
    _bstr_t bstrDescription(e.Description());

    // Print Com errors.  
    printf("Error\n");
    printf("\tCode = %08lx\n", e.Error());
    printf("\tCode meaning = %s\n", e.ErrorMessage());
    printf("\tSource = %s\n", (LPCSTR)bstrSource);
    printf("\tDescription = %s\n", (LPCSTR)bstrDescription);
    printf("Error\n");
    MessageBoxA(NULL, (LPCSTR)bstrDescription, "Database error", MB_OK | MB_ICONERROR);
}


/*
    //_CrtSetBreakAlloc(252);
    //_CrtSetBreakAlloc(259);
    //    _CrtSetBreakAlloc(267);
    //_CrtSetBreakAlloc(9554);
    //_CrtSetBreakAlloc(9553);
    //_CrtSetBreakAlloc(9552);
    */


int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_GRIDCONTROLSQL, szWindowClass, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_WINDOWS_COMBO4, szWindowClassCombo, MAX_LOADSTRING);
    MyRegisterClass(hInstance);
    MyRegisterClassCombo(hInstance);
    // Perform application initialization:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_GRIDCONTROLSQL));

    MSG msg;







    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    WheelUninitialize();
    return (int)msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_GRIDCONTROLSQL));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_GRIDCONTROLSQL);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

ATOM MyRegisterClassCombo(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProcCombo;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_GRIDCONTROLSQL));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = NULL;// MAKEINTRESOURCEW(IDC_WINDOWSPROJECT3); // NULL;// MAKEINTRESOURCEW(IDC_WINDOWSPROJECT3);
    wcex.lpszClassName = szWindowClassCombo;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}



//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // Store instance handle in our global variable

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//

LRESULT CALLBACK WndProcCombo(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // Parse the menu selections:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    //    case WM_SETFOCUS:
      //      {
        //    CreateCaret(hWnd, NULL, 2, 20);
    //        ShowCaret(hWnd);
    //    }
    break;

    case WM_KEYDOWN:
    {
        CustomKeyDown(pData, wParam);
    }
    break;
    case WM_LBUTTONDOWN:
    {
        //        POINTS   pt;
          //      pt = MAKEPOINTS(lParam);
            //    SetCaretPos(pt.x, pt.y);


        int yy;
        int nPosHorz;
        int xTextOut;
        int SumWidth;
        int delta;
        int xx;
        RECT pRect;
        POINTS   pt;
        HDC     hdc;

        pt = MAKEPOINTS(lParam);
        yy = pt.y / (-g_LogFont.lfHeight);

        if (yy + GetScrollPos(hWnd, SB_VERT) > 0)
        {
            //     SetCaretPos(pt.x, pt.y);
            HideCaret(hWnd);
            pRect = { 0 };
            TextOutRect2 = { 0,0,0,0 };
            SumWidth = 0;



            nPosHorz = GetScrollPos(hWnd, SB_HORZ);
            //        caretRefresh(hWnd);
              //      return 0;
            hdc = GetDC(hWnd);

            //SelectObject(hdc, g_hFont);
            //        SetCaretPos(pt.x + XBORDER + HEADER_CX, yy* (-g_LogFont.lfHeight) +YBORDER / 2);
            //SetCaretPos(500, 500);
            //ReleaseDC(hWnd, hdc);
            //InvalidateRect(hWnd, 0, 0);
           // PostMessage(GetParent(hWnd), WM_USER, 0, 0);
            //return 0;
            int LastxTextOut = 0;
            int LastCurx = Curx;
            int LastCury = Cury;
            for (int x = 0; x < recTable.ColCnt; x++) {
                xTextOut = HEADER_CX + XBORDER + SumWidth - nPosHorz;
                //TextOutRect.right = TextOutRect.left + rBuildings[x].width;

                if (x == LastCurx)
                    LastxTextOut = xTextOut;

                if (pt.x >= xTextOut && pt.x <= xTextOut + rBuildings[x].width)
                {


                    Curx = x;
                    Cury = yy + GetScrollPos(hWnd, SB_VERT) - 1;
                    if (rBuildings[x].type == comboColumn)

                        pm = rBuildings[Curx].RowBoundCol[Cury - recTable.StartRowPage];
                    else
                        pm = rBuildings[Curx].ValueCol[Cury - recTable.StartRowPage];

                    if (rBuildings[Curx].type != comboColumn)
                        pPm = &rBuildings[Curx].ValueCol[Cury - recTable.StartRowPage];
                    else
                        pPm = &rBuildings[Curx].RowBoundCol[Cury - recTable.StartRowPage];

                    SaveX = xTextOut;
                    SaveNetoX = HEADER_CX + XBORDER + SumWidth;
                }


                if (rBuildings[x].type == comboColumn)
                {
                    if (pt.x >= xTextOut + rBuildings[x].width - 20 && pt.x <= xTextOut + rBuildings[x].width)
                    {
                        TextOutRect2.top = yy * (-g_LogFont.lfHeight);
                        TextOutRect2.left = xTextOut + rBuildings[x].width - 20;
                        TextOutRect2.right = TextOutRect2.left + 20;
                        TextOutRect2.bottom = TextOutRect2.top + -g_LogFont.lfHeight;

                        PaintBtn(hdc, &TextOutRect2, TRUE);
                        fButtonDown = TRUE;
                        fMouseDown = TRUE;


                        if (ComboVisible == FALSE)
                        {

                            HWND hParent = hWnd;
                            RECT rcp, rcc;
                            GetClientRect(hWnd, &rcp);
                            GetWindowRect(hWnd, &rcc);
                            POINT origin;
                            origin.x = 0;
                            origin.y = 0;
                            ClientToScreen(hWnd, &origin);
                            /* offset child rect to top left */
//                            rcc.bottom -= rcc.top; /* height */
  //                          rcc.right -= rcc.left; /* width */
    //                        rcc.left = rcc.top = 0;

                            /* get top-left anchor */
                         //   rcc.left = (rcp.right - rcc.right) / 2;
                           // rcc.top = (rcp.bottom - rcc.bottom) / 2;

                            //WS_CHILD |
                            if (hWndCombo == NULL)
                            {
                                hWndCombo = CreateWindowExW(0, szWindowClassCombo, szTitle, WS_VISIBLE | WS_POPUP | WS_BORDER,
                                    origin.x + xTextOut, origin.y + TextOutRect2.bottom, rBuildings[x].width, 300, hWnd, nullptr, (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), nullptr);

                                //SetWindowLong(hWndCombo,
                                  //  GWL_EXSTYLE,
                                    //(GetWindowLong(hWndCombo, GWL_EXSTYLE) & ~WS_EX_APPWINDOW | WS_EX_TOOLWINDOW));
                            }
                            else
                            {
                                SetWindowPos(hWndCombo, NULL, origin.x + xTextOut, origin.y + TextOutRect2.bottom, rBuildings[x].width, 300, SWP_NOZORDER);
                                ShowWindow(hWndCombo, SW_SHOW);
                            }

                            //SetWindowLong(Self.Handle, GWL_EXSTYLE, GetWindowLong(Self.Handle,
                              //  GWL_EXSTYLE)
                                //and (not WS_EX_APPWINDOW) or WS_EX_TOOLWINDOW);

                            ComboVisible = TRUE;
                        }
                        else
                        {
                            ShowWindow(hWndCombo, SW_HIDE);
                            //CloseWindow(hWndCombo);
                          //  DestroyWindow(hWndCombo);
                            ComboVisible = FALSE;
                        }
                        //hWndStatic = CreateWindow(

                        //    "STATIC",

                        //    NULL,

                        //    WS_VISIBLE | WS_CHILD | SS_CENTER,

                        //    10,

                        //    10,

                        //    100,

                        //    20,

                        //    hWnd,

                        //    (HMENU)IDC_STATIC_TEXT,

                        //    (HINSTANCE)GetWindowLong(hWnd, GWL_HINSTANCE),

                        //    NULL);


                    }

                }
                SumWidth += rBuildings[x].width;
            }



            //        if ((LastCury != yy + GetScrollPos(hWnd, SB_VERT) - 1) && (LastCurx == Curx))
              //      {
                    //!= (LastCury + GetScrollPos(hWnd, SB_VERT) - 1))* (-g_LogFont.lfHeight)
            int ypx = (LastCury - GetScrollPos(hWnd, SB_VERT) + 1) * (-g_LogFont.lfHeight);
            RECT TextOutRect = { 0,0,0,0 };
            TextOutRect.top = ypx;
            TextOutRect.left = LastxTextOut;
            TextOutRect.right = TextOutRect.left + rBuildings[LastCurx].width;
            TextOutRect.bottom = ypx + -g_LogFont.lfHeight;



            //    }



                //xx = pt.x;
                //Uniscribe_MouseXToOffset(hwnd, x - XBORDER - HEADER_CX, &nCurPos, &x);

            Uniscribe_MouseXToOffset(hdc, pt.x - SaveX, &nCurPos, &SaveCtrlX);



            //        InvalidateRect(hWnd, 0, 0);
            SelectObject(hdc, g_hFont);

            if ((LastCurx >= 0 && (LastCurx != Curx || LastCury != Cury || (nSelStart - nSelEnd) > 0)) && ((LastCury - recTable.StartRowPage) >= 0 && (LastCury - recTable.StartRowPage) <= gPage))
            {
                if (rBuildings[LastCurx].type != comboColumn)
                    Uniscribe_TextOut(hdc, LastxTextOut, ypx, 0, 0, (wchar_t*)rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage].c_str(), &TextOutRect);
                else
                    Uniscribe_TextOut(hdc, LastxTextOut, ypx, 0, 0, (wchar_t*)rBuildings[LastCurx].RowBoundCol[LastCury - recTable.StartRowPage].c_str(), &TextOutRect);
            }

            //        SetCaretPos(pt.x + XBORDER + HEADER_CX, yy* (-g_LogFont.lfHeight) +YBORDER / 2);
            SetCaretPos(SaveX + SaveCtrlX, yy * (-g_LogFont.lfHeight) + YBORDER / 2);
            ShowCaret(hWnd);
            nSelStart = nCurPos;
            nSelEnd = nCurPos;


            ReleaseDC(hWnd, hdc);
            //        InvalidateRect(hWnd, 0, 0);

                    //MouseDown(hWnd, (short)LOWORD(lParam), (short)HIWORD(lParam));


            if (LastCury >= 0 && LastCury != Cury)
            {



                try {
                    if (LastCury != LastMoveCury)
                    {
                        //pRstEmployees->Move(LastCury - LastMoveCury);
                        pRstEmployees->AbsolutePosition = (PositionEnum)(LastCury + 1);
                        LastMoveCury = LastCury;

                        //                        long lGoToPos = 21;

                          //                      pRstEmployees->AbsolutePosition = (PositionEnum)lGoToPos;


                    }

                    //printf("Field is '%s '\n",(char*)((_bstr_t)pRstEmployees->AbsolutePosition));


                    if ((LastCury - recTable.StartRowPage) >= 0 && (LastCury - recTable.StartRowPage) <= gPage)
                    {


                        //if (rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage].length() == 0)
                        //{
                        //    VARIANT vt;
                        //    VariantInit(&vt); // initialize the variant
                        //    vt.vt = VT_NULL;
                        //    pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(vt);
                        //}
                        //else
                        //    pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage].c_str());


                        if (rBuildings[LastCurx].type == comboColumn)
                        {


                            if (rBuildings[LastCurx].RowBoundCol[LastCury - recTable.StartRowPage].length() == 0)
                            {
                                VARIANT vt;
                                VariantInit(&vt); // initialize the variant
                                vt.vt = VT_NULL;
                                pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(vt);
                            }
                            else
                            {
                                //pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(rBuildings[LastCurx].RowBoundCol[LastCury - recTable.StartRowPage].c_str());
                                if (rBuildings[LastCurx].setRowBoundCol(LastCury - recTable.StartRowPage))
                                    //pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(WCToVar(rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage]));
                                    pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage].c_str());
                                //pRstEmployees->Fields->GetItem("LookupName")->PutValue(rBuildings[LastCurx].RowBoundCol[LastCury - recTable.StartRowPage].c_str());


                            }
                        }
                        else
                            pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(WCToVar(rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage]));
                        //pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage].c_str());
                        //pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(vt);
                        pRstEmployees->Update();
                    }
                    pRstEmployees->AbsolutePosition = (PositionEnum)(Cury + 1);
                    //                    pRstEmployees->Move(Cury - LastMoveCury);
                    LastMoveCury = Cury;
                    //                    printf("Field is '%s %s'\n",
                      //                      (char*)((_bstr_t)pRstEmployees->GetFields()->GetItem(rBuildings[0].Source)->GetValue()),
                        //                    (char*)((_bstr_t)pRstEmployees->Fields->Item[rBuildings[1].Source]->Value));




                }
                catch (_com_error& e) {
                    PrintComError(e);
                }


            }
            else
                if (LastCurx >= 0 && LastCurx != Curx)
                {
                    pRstEmployees->Fields->GetItem(rBuildings[LastCurx].Source)->PutValue(rBuildings[LastCurx].ValueCol[LastCury - recTable.StartRowPage].c_str());
                }




            fMouseDown = TRUE;
            SetCapture(hWnd);
        }

    }
    break;

    case WM_SETFOCUS:

        CreateCaret(hWnd, NULL, 2, 20);// -g_LogFont.lfHeight);
        SetCaretPos(-100, -100);
        ShowCaret(hWnd);

        //        OnSetFocus(hWnd);
        break;
    case WM_PAINT:
    {
        unsigned int  dw1 = GetTickCount();
        PaintWnd(hWnd);
        unsigned int dw2 = GetTickCount();
        //printf("\nTime difference is %i\n", (dw2 - dw1));

        //        PAINTSTRUCT ps;
      //      HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Add any drawing code that uses hdc here...
        //    EndPaint(hWnd, &ps);


    }
    break;
    unsigned int  dw1;
    unsigned int  dw2;

    case WM_VSCROLL:
    case WM_HSCROLL:

        dw1 = GetTickCount();
        CustomVScroll(pData, LOWORD(wParam), (message == WM_VSCROLL));
        dw2 = GetTickCount();
        //printf("\nTime difference is %i\n", (dw2 - dw1));


        break;



    case WM_MOUSEWHEEL:
        CustomMouseWheel(pData, (SHORT)HIWORD(wParam));
        break;
    case WM_MOUSEMOVE:
        MouseMove(hWnd, (short)LOWORD(lParam), (short)HIWORD(lParam));
        break;

    case WM_SIZE:
    {
        RECT rcClient;
        SCROLLINFO si;
        UINT uWidth = LOWORD(lParam);
        UINT uHeight = HIWORD(lParam);
        // Note the page is computed so that it reserves some space for column
        // and row headers in the client area.


        si.cbSize = sizeof(SCROLLINFO);
        si.fMask = SIF_PAGE;
        si.nPage = (uWidth > HEADER_CX ? uWidth - HEADER_CX : 0);
        SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);

        // The above may change client area size, so ask for it.
        GetClientRect(hWnd, &rcClient);
        uHeight = rcClient.bottom - rcClient.top;
        si.fMask = SIF_PAGE;
        gPage = ((uHeight - pData->cyFont) / pData->cyFont);
        si.nPage = gPage;

        //        si.nPage = (uHeight > pData->cyFont ? uHeight - pData->cyFont : 0);
        SetScrollInfo(hWnd, SB_VERT, &si, TRUE);

    }
    break;
    case WM_LBUTTONUP:
    {
        if (fMouseDown == TRUE)
        {
            HDC     hdc;
            hdc = GetDC(hWnd);
            if (fButtonDown == TRUE)
            {
                PaintBtn(hdc, &TextOutRect2, FALSE);
                fButtonDown = FALSE;
            }
            fMouseDown = FALSE;
            ReleaseDC(hWnd, hdc);
        }
        MouseUp(hWnd, (short)LOWORD(lParam), (short)HIWORD(lParam));
    }
    break;

    case WM_KILLFOCUS:
    {
        HideCaret(hWnd);
        DestroyCaret();
    }
    break;
    case WM_SETFONT:
    {
        HDC hDC;
        HFONT hFontOld;
        TEXTMETRIC tm;

        pData->hFont = (HFONT)wParam;

        // Remember height of the HFONT:
        hDC = GetDC(NULL);
        hFontOld = (HFONT)SelectObject(hDC, (pData->hFont != NULL ? pData->hFont : GetStockObject(SYSTEM_FONT)));
        GetTextMetrics(hDC, &tm);
        SelectObject(hDC, hFontOld);
        pData->cyFont = tm.tmHeight;


    }
    break;
    case WM_CREATE:
    {


        WheelInitialize();
        SCRIPT_DIGITSUBSTITUTE scriptDigitSubstitute;
        ScriptRecordDigitSubstitution(LOCALE_USER_DEFAULT, &scriptDigitSubstitute);
        g_LogFont.lfHeight = -MulDiv(15, GetDeviceCaps(GetDC(hWnd), LOGPIXELSY), 72);
        pData = (CustomData*)malloc(sizeof(CustomData));
        if (pData == NULL)
            return FALSE;
        pData->hwnd = hWnd;

        pData->cyFont = -g_LogFont.lfHeight;
        lstrcpy(g_LogFont.lfFaceName, L"Times New Roman");
        g_hFont = CreateFontIndirect(&g_LogFont);
        pData->hFont = g_hFont;
        ghWnd = hWnd;

        int oo1 = 1;
        int oo = 1;

        if (FAILED(::CoInitialize(NULL)))
            return -1;
        OpenConnection();
        InitTables();
        OpenRecordSet();


        GetRowsX(0);

        ::CoUninitialize();

        SCROLLINFO si;

        si.cbSize = sizeof(SCROLLINFO);
        si.fMask = SIF_RANGE;
        si.nMin = 0;
        si.nMax = recTable.Widths;
        SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);


        //        OpenConnection();
          //      _ConnectionPtr pConn;
        //        CoGetInterfaceAndReleaseStream(m_pStream, __uuidof(_Connection), &pConn);
    }
    break;


    case WM_CHAR:
    {
        if (rBuildings[Curx].type != comboColumn)
            pPm = &rBuildings[Curx].ValueCol[Cury - recTable.StartRowPage];
        else
            pPm = &rBuildings[Curx].RowBoundCol[Cury - recTable.StartRowPage];

        for (int i = 0; i < (int)LOWORD(lParam); i++)
        {
            switch (wParam)
            {
            case '\b':          // backspace  
                if ((*pPm).length() > 0)
                {
                    if (nSelStart != nSelEnd)
                    {
                        if (nSelStart > nSelEnd)
                        {
                            int tmp = nSelStart;
                            nSelStart = nSelEnd;
                            nSelEnd = tmp;
                        }
                        (*pPm) = (*pPm).substr(0, nSelStart) + (*pPm).substr(nSelEnd, (*pPm).length() - nSelEnd);
                        if (nCurPos == nSelEnd)
                            nCurPos = nCurPos - (nSelEnd - nSelStart);
                        nSelStart = 0;
                        nSelEnd = 0;
                    }
                    else
                    {
                        if (nCurPos > 0)
                        {
                            (*pPm) = (*pPm).substr(0, nCurPos - 1) + (*pPm).substr(nCurPos, (*pPm).length() - nCurPos);
                            nCurPos--;
                        }
                        ///caretRefresh(hWnd);
                    }

                };
                break;

            default:            // character codes  
                wstring lcl = (*pPm);
                lcl = lcl + (TCHAR)wParam;
                if ((*pPm).length() - nCurPos)
                {
                    int eer = 0;
                }
                // wstring lcl1 = L"12";
              //   lcl1 = lcl1.substr(0, 0) + (TCHAR)wParam + (*pPm).substr(nCurPos, (*pPm).length() - nCurPos);
                (*pPm) = (*pPm).substr(0, nCurPos) + (TCHAR)wParam + (*pPm).substr(nCurPos, (*pPm).length() - nCurPos);
                nCurPos++;
                //caretRefresh(hWnd);
                nSelStart = nCurPos;
                nSelEnd = nCurPos;
                break;
            }
        }





        HDC hdc = GetDC(hWnd);

        SelectObject(hdc, g_hFont);
        RECT TextOutRect = { 0,0,0,0 };
        TextOutRect.top = (Cury - GetScrollPos(hWnd, SB_VERT) + 1) * (-g_LogFont.lfHeight);
        TextOutRect.left = SaveNetoX - GetScrollPos(hWnd, SB_HORZ);
        TextOutRect.right = TextOutRect.left + rBuildings[Curx].width;
        TextOutRect.bottom = TextOutRect.top - g_LogFont.lfHeight;
        if (rBuildings[Curx].type != comboColumn)
            Uniscribe_TextOutCaret(hdc, TextOutRect.left, TextOutRect.top, 0, 0, (*pPm), &TextOutRect);
        else
            Uniscribe_TextOutCaret(hdc, TextOutRect.left, TextOutRect.top, 0, 0, (*pPm), &TextOutRect);
        //        SetCaretPos(SaveX + SaveCtrlX, TextOutRect.top + YBORDER / 2);
          //      ShowCaret(hWnd);


        ReleaseDC(hWnd, hdc);


    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
