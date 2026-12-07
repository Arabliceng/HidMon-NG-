// report.cpp : implementation file
//

#include "stdafx.h"
#include <time.h>
#include "report.h"
#include "HidMon_ng.h"
#include "HidMon_ngDlg.h"



#include <lmcons.h>

#include <atlbase.h>

#include <winbase.h>




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifndef VK_BROWSER_BACK
#define VK_BROWSER_BACK        0xA6
#define VK_BROWSER_FORWARD     0xA7
#define VK_BROWSER_REFRESH     0xA8
#define VK_BROWSER_STOP        0xA9
#define VK_BROWSER_SEARCH      0xAA
#define VK_BROWSER_FAVORITES   0xAB
#define VK_BROWSER_HOME        0xAC





#define VK_BB 0xBB

#define VK_C0 0xC0  

#define VK_DE 0xDE
#define VK_DB 0xDB
#define VK_DD 0xDD
#define VK_BE 0xBE
#define VK_BC 0xBC
#define VK_BD 0xBD
#define VK_BA 0xBA
#define VK_DC 0xDC
#define       VK_BF 0xBF
#define VK_VOLUME_MUTE         0xAD
#define VK_VOLUME_DOWN         0xAE
#define VK_VOLUME_UP           0xAF

#define VK_MEDIA_NEXT_TRACK    0xB0
#define VK_MEDIA_PREV_TRACK    0xB1
#define VK_MEDIA_STOP          0xB2
#define VK_MEDIA_PLAY_PAUSE    0xB3
#define VK_SLEEP 0x5F
#endif

HHOOK g_hHook = NULL;

CString toto;

CString output;
LRESULT CALLBACK LowLevelKeyboardProc(
    int nCode,
    WPARAM wParam,
    LPARAM lParam)
{
    if (nCode == HC_ACTION)
    {
        
 KBDLLHOOKSTRUCT *pKey =
            (KBDLLHOOKSTRUCT *)lParam;
        if (wParam == WM_KEYDOWN ||
            wParam == WM_SYSKEYDOWN)
        {
            HWND hWnd = AfxGetMainWnd()->GetSafeHwnd();

            if (hWnd != NULL)
            {
                ::PostMessage(
                    hWnd,
                    WM_KEY_HOOK,
                    (WPARAM)pKey->vkCode,
                    0);
            }
        }
    }

    return CallNextHookEx(
        g_hHook,
        nCode,
        wParam,
        lParam);
}
/////////////////////////////////////////////////////////////////////////////
// report dialog
























report::report(CWnd* pParent /*=NULL*/)
	: CDialog(report::IDD, pParent)
{
	//{{AFX_DATA_INIT(report)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

BOOL report::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.



 g_hHook = SetWindowsHookEx(
                    WH_KEYBOARD_LL,
                    LowLevelKeyboardProc,
                    AfxGetInstanceHandle(),
                    0);

    if (g_hHook == NULL)
    {
        AfxMessageBox("Unable to install keyboard hook.");
    }

	return TRUE; 
}
void report::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(report)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(report, CDialog)

	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	 ON_MESSAGE(WM_KEY_HOOK,OnKeyHook)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// report message handlers

void report::OnOK() 
{
	




AfxMessageBox(
    _T("DANGER! IMPORTANT WARNING!\n\n")
    _T("Please unplug the USB device before returning to the normal desktop.\n\n")
    _T("DO NOT CONTINUE until the USB device is disconnected!"),
    MB_OK | MB_ICONERROR | MB_TOPMOST
);




	
	DWORD i=0;
LONG lResult1 = 0;
	CRegKey reg;
		//open the required registry key
	LPCTSTR lpszKey = "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\System";
    lResult1 = reg.Open(HKEY_CURRENT_USER,lpszKey);
		if(lResult1!=ERROR_SUCCESS)
	{	reg.Create(HKEY_CURRENT_USER,lpszKey,REG_NONE,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,NULL,NULL);
		
		 lResult1 = reg.Open(HKEY_CURRENT_USER,lpszKey);
	}
		//check if opened successfully
	
		//set the value

	lResult1 = reg.SetValue(i,"DisableTaskMgr");
	
		//done, close and return success
	reg.Close();


HDESK  g_hDefaultDesktop =
        OpenDesktop(_T("Default"),
                    0,
                    FALSE,
                    GENERIC_ALL);

	SwitchDesktop( g_hDefaultDesktop);
	exit(0);

}
void report::OnDestroy()
{
    if (g_hHook != NULL)
    {
        UnhookWindowsHookEx(g_hHook);
        g_hHook = NULL;
    }

    CDialog::OnDestroy();
}


CString report::GetKeyText(UINT vk)
{
	
	
	switch (vk)
{
case VK_CONTROL:   return "Ctrl\n";
case VK_LCONTROL:  return "Left Ctrl\n";
case VK_RCONTROL:  return "Right Ctrl\n";

case VK_SHIFT:     return "Shift\n";
case VK_LSHIFT:    return "Left Shift\n";
case VK_RSHIFT:    return "Right Shift\n";

case VK_MENU:      return "Alt\n";
case VK_LMENU:     return "Left Alt\n";
case VK_RMENU:     return "Right Alt\n";


case VK_DB:
    return (GetAsyncKeyState(VK_SHIFT) & 0x8000) ? "{" : "[";
case VK_DD:
    return (GetAsyncKeyState(VK_SHIFT) & 0x8000) ? "}" : "]";

case VK_C0:      return "`";
case VK_BB:     return"=";
case VK_DE:     return  "\"";


case VK_BE:     return ".";


case VK_BC:   return  "\'";


case VK_BD:     return "-";
case VK_BA:     return ";";
case VK_DC:      return"\\";
case VK_RETURN:    return "Enter\n";
case VK_SPACE:     return " ";
case VK_BACK:      return "Backspace\n";
case VK_TAB:       return "Tab\n";
case VK_ESCAPE:    return "Esc\n";
case VK_CAPITAL:   return "Caps Lock\n";

case VK_LEFT:      return "Left\n";
case VK_RIGHT:     return "Right\n";
case VK_UP:        return "Up\n";
case VK_DOWN:      return "Down\n";

case VK_INSERT:    return "Insert\n";
case VK_DELETE:    return "Delete\n";
case VK_HOME:      return "Home\n";
case VK_END:       return "End\n";
case VK_PRIOR:     return "Page Up\n";
case VK_NEXT:      return "Page Down\n";

case VK_SNAPSHOT:  return "Print Screen\n";
case VK_SCROLL:    return "Scroll Lock\n";
case VK_PAUSE:     return "Pause\n";

case VK_NUMLOCK:   return "Num Lock\n";

case VK_NUMPAD0:   return "Num 0";
case VK_NUMPAD1:   return "Num 1";
case VK_NUMPAD2:   return "Num 2";
case VK_NUMPAD3:   return "Num 3";
case VK_NUMPAD4:   return "Num 4";
case VK_NUMPAD5:   return "Num 5";
case VK_NUMPAD6:   return "Num 6";
case VK_NUMPAD7:   return "Num 7";
case VK_NUMPAD8:   return "Num 8";
case VK_NUMPAD9:   return "Num 9";

case VK_MULTIPLY:  return "Num *";
case VK_ADD:       return "Num +";
case VK_SEPARATOR: return "Num Separator";
case VK_SUBTRACT:  return "Num -";
case VK_DECIMAL:   return "Num .";
case VK_DIVIDE:    return "Num /";
case VK_BF:    return "Num /";
case VK_APPS:      return "Menu\n";

case VK_LWIN:      return "Left Win\n";
case VK_RWIN:      return "Right Win\n";

case VK_BROWSER_BACK:      return "Browser Back\n";
case VK_BROWSER_FORWARD:   return "Browser Forward\n";
case VK_BROWSER_REFRESH:   return "Browser Refresh\n";
case VK_BROWSER_STOP:      return "Browser Stop\n";
case VK_BROWSER_SEARCH:    return "Browser Search\n";
case VK_BROWSER_FAVORITES: return "Browser Favorites\n";
case VK_BROWSER_HOME:      return "Browser Home\n";

case VK_VOLUME_MUTE:       return "Volume Mute\n";
case VK_VOLUME_DOWN:       return "Volume Down\n";
case VK_VOLUME_UP:         return "Volume Up\n";
case VK_MEDIA_NEXT_TRACK:  return "Next Track\n";
case VK_MEDIA_PREV_TRACK:  return "Previous Track\n";
case VK_MEDIA_STOP:        return "Stop\n";
case VK_MEDIA_PLAY_PAUSE:  return "Play/Pause\n";

case VK_SLEEP:     return "Sleep\n";
}

   if (vk >= 'A' && vk <= 'Z')
    return CString((char)vk);

if (vk >= '0' && vk <= '9')
    return CString((char)vk);

if (vk >= VK_F1 && vk <= VK_F12)
{
    CString s;
    s.Format("F%d", vk - VK_F1 + 1);
	s+="\n";
    return s;
}

CString s;
s.Format("VK_%02X", vk);

return s;
}

LRESULT report::OnKeyHook(
    WPARAM wParam,
    LPARAM lParam)
{
  /* char szName[64];

LONG lParam1 = MapVirtualKey((UINT)wParam, 0) << 16;

GetKeyNameText(
    lParam1,
    szName,
    sizeof(szName));

char szText[128];

wsprintf(
    szText,
    "Key : %s (VK=%02X)",
    szName,
    (UINT)wParam);
 
 toto=toto+ szName;

AfxMessageBox( toto);
//SetDlgItemText(IDC_STATIC_STATUS, szText);
    return 0;*/
	UINT vk;
int pcon=0;
UINT vk1 = (UINT)wParam;

    // Detect Ctrl + Shift + Esc
  if (vk1 == VK_ESCAPE &&
    (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
    (GetAsyncKeyState(VK_SHIFT) & 0x8000))
  {  ////output += "\r\nTask Manger call \n\n";
    //AfxMessageBox("Ctrl+Shift+Esc detected\n");

        // Shortcut detected.
        // Do not suppress the Windows recovery shortcut.
    }




  if (vk1 == 'R' &&
    ((GetAsyncKeyState(VK_LWIN) & 0x8000) ||
     (GetAsyncKeyState(VK_RWIN) & 0x8000)))
  {
  
  pcon=1;
  
  }

 CString key =  GetKeyText((UINT)wParam);

    if (vk == VK_RETURN)
    {
        output += "\r\n";
    }
    else if (vk == VK_SPACE)
    {
        output += " ";
    }
    else if (key.GetLength() == 1)
    {
        output += key;
    }
    else
    {
        output += "\r\n[" + key + "]\r\n";
    }

if (pcon==1)
 { output += "\r\t";
 pcon=0;}


   
//AfxMessageBox( output);
    SetDlgItemText(IDC_EDIT1, output);    // or AfxMessageBox(toto)

    return 0;
}




static CString XmlEscape(const CString& input)
{
    CString output;
    int i;

    for (i = 0; i < input.GetLength(); i++)
    {
        TCHAR ch = input[i];

        switch (ch)
        {
        case '&':
            output += "&amp;";
            break;

      //  case '<':
           //// output += "&lt;";
           // break;

       // case '>':
           // output += "&gt;";
           // break;

        //case '"':
           // output += "&quot;";
          //  break;

       // case '\'':
         //   output += "&apos;";
          //  break;

        default:
            // XML 1.0 excludes most control characters.
            if (ch == 9 || ch == 10 || ch == 13 ||
                (ch >= 32 && ch != 0xFFFE &&
                 ch != 0xFFFF))
            {
                output += ch;
            }
            break;
        }
    }

    return output;
}






CString DecodeKeyboard(CString input)
{
    CString output;
    CString key;
    int pos = 0;
    int mods = 0;

    const int SHIFT = 1;
    const int CTRL  = 2;
    const int ALT   = 4;
    const int WIN   = 8;

    while (pos < input.GetLength())
    {
        while (pos < input.GetLength() &&
               input[pos] == ' ')
            pos++;

        if (pos >= input.GetLength())
            break;

        // Read special marker
        if (input[pos] == '[')
        {
            int end = input.Find(']', pos);

            if (end < 0)
                break;

            key = input.Mid(pos + 1, end - pos - 1);
            key.TrimLeft();
            key.TrimRight();

            // Modifier detection
            if (key.Find("Shift") >= 0)
                mods |= SHIFT;
            else if (key.Find("Ctrl") >= 0 ||
                     key.Find("Control") >= 0)
                mods |= CTRL;
            else if (key.Find("Alt") >= 0)
                mods |= ALT;
            else if (key.Find("Win") >= 0)
                mods |= WIN;

            // Special keys
            else if (key == "Enter")
                output += "\r\n";
            else if (key == "Tab")
                output += "\t";
            else if (key == "Space")
                output += " ";
            else
            {
                if (mods)
                {
                    if (mods & CTRL)  output += "CTRL+";
                    if (mods & ALT)   output += "ALT+";
                    if (mods & SHIFT) output += "SHIFT+";
                    if (mods & WIN)   output += "WIN+";

                    output += key;
                    output += " ";
                }
                else
                {
                    output += "[" + key + "]";
                }

                mods = 0;
            }

            pos = end + 1;
            continue;
        }

        // Read ordinary token
        int start = pos;

        while (pos < input.GetLength() &&
               input[pos] != ' ' &&
               input[pos] != '[')
            pos++;

        key = input.Mid(start, pos - start);

        // Process each character
        for (int i = 0; i < key.GetLength(); i++)
        {
            TCHAR c = key[i];

            if (mods & (CTRL | ALT | WIN))
            {
                if (mods & CTRL) output += "CTRL+";
                if (mods & ALT) output += "ALT+";
                if (mods & SHIFT) output += "SHIFT+";
                if (mods & WIN) output += "WIN+";

                output += c;
                output += " ";
            }
            else if (mods & SHIFT)
            {
                if (c >= 'a' && c <= 'z')
                    c = c - 32;
                else
                {
                    switch (c)
                    {
                    case '1': c='!'; break;
                    case '2': c='@'; break;
                    case '3': c='#'; break;
                    case '4': c='$'; break;
                    case '5': c='%'; break;
                    case '6': c='^'; break;
                    case '7': c='&'; break;
                    case '8': c='*'; break;
                    case '9': c='('; break;
                    case '0': c=')'; break;
                    case '=': c='+'; break;
                    case '[': c='{'; break;
                    case ']': c='}'; break;
                    case ';': c=':'; break;
                    case '\'': c='"'; break;
                    case ',': c='<'; break;
                    case '.': c='>'; break;
                    case '/': c='?'; break;
                    case '-': c='_'; break;
                    case '\\': c='|'; break;
                    case '`': c='~'; break;
                    }
                }

                output += c;
            }
            else
            {
                output += c;
            }

            mods = 0;
        }
    }

    return output;
}


void report::OnButton2() 
{


////////////////////////////////////////////////

CString escaped;
 CString text;
    GetDlgItemText(IDC_EDIT1, text);

   
    CString modifiers;
    CString allCommands;

    int pos = 0;

    while (pos < text.GetLength())
    {
        int end = text.Find('\n', pos);

        CString line;

        if (end == -1)
        {
            line = text.Mid(pos);
            pos = text.GetLength();
        }
        else
        {
            line = text.Mid(pos, end - pos);
            pos = end + 1;
        }

        line.TrimLeft();
        line.TrimRight();

        if (line.IsEmpty())
            continue;

        // Detect modifier keys.
        if (line.CompareNoCase("[Ctrl]") == 0)
        {
            modifiers += "Ctrl+";
            continue;
        }

        if (line.CompareNoCase("[Shift]") == 0)
        {
            modifiers += "Shift+";
            continue;
        }

        if (line.CompareNoCase("[Alt]") == 0)
        {
            modifiers += "Alt+";
            continue;
        }

        if (line.CompareNoCase("[Left Win]") == 0)
        {
            modifiers += "Left Win+";
            continue;
        }

        if (line.CompareNoCase("[Right Win]") == 0)
        {
            modifiers += "Right Win+";
            continue;
        }

        CString command;

        if (!modifiers.IsEmpty())
        {
            // First character belongs to the shortcut.
            command = modifiers + line.Left(1);

            modifiers.Empty();

            // Remaining characters are separate text.
            CString remaining = line.Mid(1);

            if (!remaining.IsEmpty())
            {
                if (true)
                {
                    command += remaining;
                }
                else
                {
                    if (!allCommands.IsEmpty())
                        allCommands += "\r\n";

                    allCommands += command;
                    command = remaining;
                }
            }
        }
        else
        {
            command = line;
        }

        if (true)
        {
            if (!allCommands.IsEmpty())
                allCommands += "\r\n";

            allCommands += command;
        }
        else
        {
            CString escaped = XmlEscape(command);

          //  fprintf(fp, "    <Command>%s</Command>\r\n",
                 //   (LPCSTR)escaped);
        }
    }

    // Export remaining commands as one tag.
    if (true && !allCommands.IsEmpty())
    { allCommands.Remove('\n');
	allCommands.Remove('\r');
        escaped = XmlEscape(allCommands);
//AfxMessageBox(escaped);
       
    }

  















///////////////////////////////////////////////////////////











//AfxMessageBox("xXX");




CString source, decoded;

//GetDlgItemText(IDC_EDIT1, source);

decoded = DecodeKeyboard(escaped);

SetDlgItemText(IDC_EDIT1, decoded);

}
void report::OnButton1() 
{
	
// Ask user how to export.
    int choice = AfxMessageBox(
        "Export all commands as ONE XML tag?\n\n"
        "YES = One Command tag\n"
        "NO  = Multiple Command tags",
        MB_YESNO | MB_ICONQUESTION
    );

    BOOL oneTag = (choice == IDYES);

    CFileDialog dlg(
        FALSE,
        "xml",
        "Commands.xml",
        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        "XML Files (*.xml)|*.xml|All Files (*.*)|*.*||",
        this
    );

    if (dlg.DoModal() != IDOK)
        return;

    FILE *fp = fopen(dlg.GetPathName(), "wb");

    if (fp == NULL)
    {
        AfxMessageBox("Cannot create XML file.");
        return;
    }

    CString text;
    GetDlgItemText(IDC_EDIT1, text);

    fprintf(fp, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n");
    fprintf(fp, "<ETWGroup>\r\n");

    CString modifiers;
    CString allCommands;

    int pos = 0;

    while (pos < text.GetLength())
    {
        int end = text.Find('\n', pos);

        CString line;

        if (end == -1)
        {
            line = text.Mid(pos);
            pos = text.GetLength();
        }
        else
        {
            line = text.Mid(pos, end - pos);
            pos = end + 1;
        }

        line.TrimLeft();
        line.TrimRight();

        if (line.IsEmpty())
            continue;

        // Detect modifier keys.
        if (line.CompareNoCase("[Ctrl]") == 0)
        {
            modifiers += "Ctrl+";
            continue;
        }

        if (line.CompareNoCase("[Shift]") == 0)
        {
            modifiers += "Shift+";
            continue;
        }

        if (line.CompareNoCase("[Alt]") == 0)
        {
            modifiers += "Alt+";
            continue;
        }

        if (line.CompareNoCase("[Left Win]") == 0)
        {
            modifiers += "Left Win+";
            continue;
        }

        if (line.CompareNoCase("[Right Win]") == 0)
        {
            modifiers += "Right Win+";
            continue;
        }

        CString command;

        if (!modifiers.IsEmpty())
        {
            // First character belongs to the shortcut.
            command = modifiers + line.Left(1);

            modifiers.Empty();

            // Remaining characters are separate text.
            CString remaining = line.Mid(1);

            if (!remaining.IsEmpty())
            {
                if (oneTag)
                {
                    command += remaining;
                }
                else
                {
                    if (!allCommands.IsEmpty())
                        allCommands += "\r\n";

                    allCommands += command;
                    command = remaining;
                }
            }
        }
        else
        {
            command = line;
        }

        if (oneTag)
        {
            if (!allCommands.IsEmpty())
                allCommands += "\r\n";

            allCommands += command;
        }
        else
        {
            CString escaped = XmlEscape(command);

            fprintf(fp, "    <Command>%s</Command>\r\n",
                    (LPCSTR)escaped);
        }
    }

    // Export remaining commands as one tag.
    if (oneTag && !allCommands.IsEmpty())
    {
        CString escaped = XmlEscape(allCommands);

        fprintf(fp, "    <Command>%s</Command>\r\n",
                (LPCSTR)escaped);
    }

    fprintf(fp, "</ETWGroup>\r\n");

    fclose(fp);

    AfxMessageBox("Commands exported successfully.please remove usb before press return button ");
}