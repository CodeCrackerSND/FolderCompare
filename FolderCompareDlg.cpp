// FolderCompareDlg.cpp : implementation file
//

#include "stdafx.h"
#include "FolderCompare.h"
#include "FolderCompareDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFolderCompareDlg dialog

CFolderCompareDlg::CFolderCompareDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFolderCompareDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFolderCompareDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CFolderCompareDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFolderCompareDlg)
	DDX_Control(pDX, IDC_EDIT2, m_edit2);
	DDX_Control(pDX, IDC_EDIT1, m_edit1);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CFolderCompareDlg, CDialog)
	//{{AFX_MSG_MAP(CFolderCompareDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	ON_BN_CLICKED(IDC_BUTTON3, OnButton3)
	ON_BN_CLICKED(IDC_BUTTON4, OnButton4)
	ON_BN_CLICKED(IDC_BUTTON5, OnButton5)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFolderCompareDlg message handlers

BOOL CFolderCompareDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	((CButton*) GetDlgItem(IDC_CHECK1))->SetCheck(BST_CHECKED);// check short name checkbox on

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CFolderCompareDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CFolderCompareDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CFolderCompareDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here

BROWSEINFO bi = {0};
bi.lpszTitle = _T("Browse for Folder");
LPITEMIDLIST pidl = SHBrowseForFolder(&bi);

if ( pidl != NULL )
{
TCHAR tszPath[MAX_PATH] = _T("\0");

if ( SHGetPathFromIDList(pidl, tszPath) == TRUE )
{

// Get the Edit by using CtrlID.
CEdit* pEdit = (CEdit*) GetDlgItem( IDC_EDIT1 );  
    // Set the password char.
pEdit->SetWindowText( tszPath);

}
}
}

void CFolderCompareDlg::OnButton2() 
{
	// TODO: Add your control notification handler code here
BROWSEINFO bi = {0};
bi.lpszTitle = _T("Browse for Folder");
LPITEMIDLIST pidl = SHBrowseForFolder(&bi);

if ( pidl != NULL )
{
TCHAR tszPath[MAX_PATH] = _T("\0");

if ( SHGetPathFromIDList(pidl, tszPath) == TRUE )
{

// Get the Edit by using CtrlID and set the path
((CEdit*) GetDlgItem(IDC_EDIT2))->SetWindowText( tszPath);

}
}

}


void WriteTextToFile(char* text)
{

	CFileDialog dlg(FALSE);  // save dialog
    //dlg.m_ofn.nMaxFile = 511;
    dlg.m_ofn.lpstrFilter="All Files (*.txt)\0*.txt\0\0\0";
    dlg.m_ofn.lpstrTitle="Save result into txt file:";

    if (dlg.DoModal() == IDOK)
    {

	CString filename = dlg.GetPathName();

	 int stringlen = strlen(filename);
     char* lowerstr = new char[stringlen+1];

	 for (int i=0;i<stringlen;i++)
     lowerstr[i] = tolower(filename[i]);

     lowerstr[stringlen] = 00; // mark the end of string

     if (stringlen>=4&&lowerstr[stringlen-4]=='.'&&lowerstr[stringlen-3]=='t'&&
		lowerstr[stringlen-2]=='x'&&lowerstr[stringlen-1]=='t')
     {  // if the file end with .txt extension

     }
	 else
	 {  // add txt extension
	  filename = filename+".txt";
	 }

	 HANDLE hFile; 
	 DWORD dwBytesToWrite = (DWORD)strlen(text);
	 DWORD dwBytesWritten = 0;
    hFile = CreateFile(filename,                // name of the write
                       GENERIC_WRITE,          // open for writing
                       0,                      // do not share
                       NULL,                   // default security
                       CREATE_NEW,             // create new file only
                       FILE_ATTRIBUTE_NORMAL,  // normal file
                       NULL);                  // no attr. template

    if (hFile != INVALID_HANDLE_VALUE) 
    {
    BOOL bErrorFlag = WriteFile( 
                    hFile,           // open file handle
                    text,			 // start of data to write
                    dwBytesToWrite,  // number of bytes to write
                    &dwBytesWritten, // number of bytes that were written
                    NULL);            // no overlapped structure
	
	CloseHandle(hFile);
	}

	}
}


const int maxCount = (4096*4096)/4;  // ~16 MB / 4 -> 4 million files
const int maxMemory = 4096*4096;  // ~16 MB
const int dividedMem = maxMemory>>2;  // dividedMem = maxMemory/4
const int RealMemoryAlloc = maxMemory+4096;

int emptycnt1 = 0;
CString *emptylist1 = new CString[maxCount];
int emptycnt2 = 0;
CString *emptylist2 = new CString[maxCount];

void CFolderCompareDlg::OnButton3() 
{
	// TODO: Add your control notification handler code here
	bool isShortNames = (((CButton*) GetDlgItem(IDC_CHECK1))->GetCheck()==1);
	CString DirPath1;
	m_edit1.GetWindowText(DirPath1);

	CString DirPath2;
	m_edit2.GetWindowText(DirPath2);

//	if (DirPath1.IsEmpty()||DirPath2.IsEmpty())
//	return;

	emptycnt1 = 0;
	emptycnt2 = 0;

	int first_count = 0;
	CString *list1 = new CString[maxCount];
	AddFilesRecursive(DirPath1,list1, &first_count, emptylist1, &emptycnt1);
	
	int second_count = 0;
	CString *list2 = new CString[maxCount];
	AddFilesRecursive(DirPath2,list2, &second_count,emptylist2, &emptycnt2);

	int i;
	CString *shortlist1 = new CString[first_count];
	for (i=0;i<first_count;i++)
	{

	shortlist1[i] = list1[i];
	shortlist1[i] = shortlist1[i].Right(shortlist1[i].GetLength()-DirPath1.GetLength());
	if (shortlist1[i].GetAt(0)=='\\')
	shortlist1[i] = shortlist1[i].Right(shortlist1[i].GetLength()-1);

	}


	int j;
	CString *shortlist2 = new CString[second_count];
	for (j=0;j<second_count;j++)
	{

	shortlist2[j] = list2[j];
	shortlist2[j] = shortlist2[j].Right(shortlist2[j].GetLength()-DirPath2.GetLength());
	if (shortlist2[j].GetAt(0)=='\\')
	shortlist2[j] = shortlist2[j].Right(shortlist2[j].GetLength()-1);

	}

	CWnd *result_edit = GetDlgItem(IDC_EDIT3);
	CString log_ = CString(_T("Comparing: \r\n"));

	log_ = log_+CString(_T("Not present on first path:\r\n"));

	int present_count = 0;
	int *first_present = new int[first_count];
	int *second_present = new int[first_count];

	for (i=0;i<second_count;i++)
	{

	bool isThere = false;

	for (j=0;j<first_count;j++)
	{

	if (shortlist2[i].Compare(shortlist1[j])==0)
	{


	first_present[present_count] = j;
	second_present[present_count] = i;
	present_count++;
	isThere = true;
	break;
	}

	}


	if (!isThere)
	{
	if (isShortNames)
	log_ = log_+shortlist2[i]+CString(_T("\r\n"));
	else
	log_ = log_+list2[i]+CString(_T("\r\n"));

	}


	}

	
	log_ = log_+"\r\n"+CString(_T("Not present on second path:\r\n"));

	//

	for (i=0;i<first_count;i++)
	{

	bool isThere = false;

	for (j=0;j<second_count;j++)
	{

	if (shortlist1[i].Compare(shortlist2[j])==0)
	{
	isThere = true;
	break;
	}

	}


	if (!isThere)
	{
	if (isShortNames)
	log_ = log_+shortlist1[i]+CString(_T("\r\n"));
	else
	log_ = log_+list1[i]+CString(_T("\r\n"));
	}



	}


	bool NoContextSearch = (((CButton*) GetDlgItem(IDC_CHECK2))->GetCheck()==1);

	if (!NoContextSearch)
	{
	log_ = log_+"\r\n"+CString(_T("Different files: \r\n"));
	const DWORD CHUNK_SIZE = 1024 * 1024; // 1 MB
	unsigned char* FileBytes1 = (unsigned char*)GlobalAlloc (GMEM_ZEROINIT,CHUNK_SIZE);
	unsigned char* FileBytes2 = (unsigned char*)GlobalAlloc (GMEM_ZEROINIT,CHUNK_SIZE);

	for (i=0;i<present_count;i++)
	{

		bool IsOk1 = false;
		bool IsOk2 = false;
		DWORD FileSize1,FileSize2;

		// Open the file
		HANDLE hFile1 = CreateFile(list1[first_present[i]],
			GENERIC_READ,
			FILE_SHARE_READ,
			NULL,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_SYSTEM | FILE_FLAG_SEQUENTIAL_SCAN,
			NULL);

		if (hFile1 == INVALID_HANDLE_VALUE)
			continue;

		FileSize1 = GetFileSize (hFile1,0);
		HANDLE hFile2 = CreateFile(list2[second_present[i]],
			GENERIC_READ,
			FILE_SHARE_READ,
			NULL,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_SYSTEM | FILE_FLAG_SEQUENTIAL_SCAN,
			NULL);

    if (hFile2 == INVALID_HANDLE_VALUE)
    {
        CloseHandle(hFile1);
        continue;
    }

	FileSize1 = GetFileSize(hFile1, NULL);
    FileSize2 = GetFileSize(hFile2, NULL);

	bool different = false;

	if (FileSize1!=FileSize2)
	different = true;
	else
    {
        DWORD bytesRead1 = 0;
        DWORD bytesRead2 = 0;

        while (true)
        {
            BOOL ok1 = ReadFile(
                hFile1,
                FileBytes1,
                CHUNK_SIZE,
                &bytesRead1,
                NULL);

            BOOL ok2 = ReadFile(
                hFile2,
                FileBytes2,
                CHUNK_SIZE,
                &bytesRead2,
                NULL);

            if (!ok1 || !ok2)
            {
                different = true;
                break;
            }

            if (bytesRead1 != bytesRead2)
            {
                different = true;
                break;
            }

            // EOF
            if (bytesRead1 == 0)
                break;

            if (memcmp(FileBytes1, FileBytes2, bytesRead1) != 0)
            {
                different = true;
                break;
            }
        }
    }

    if (different)
    {
        if (isShortNames)
            log_ += shortlist1[first_present[i]] + CString(_T("\r\n"));
        else
            log_ += list1[first_present[i]] + CString(_T("\r\n"));
    }

CloseHandle(hFile1);
CloseHandle(hFile2);


	}  // end of context search

// release memory: (destroy array)
delete[] list1;
delete[] list2;
delete[] shortlist1;
delete[] shortlist2;
delete[] first_present;
delete[] second_present;

if (FileBytes1!=0)
GlobalFree(FileBytes1);
if (FileBytes2!=0)
GlobalFree(FileBytes2);
	

}

if (((CButton*) GetDlgItem(IDC_CHECK3))->GetCheck()==1)
WriteTextToFile(log_.GetBuffer(0));
else
result_edit->SetWindowText(log_);


}



void CFolderCompareDlg::AddFilesRecursive(CString folder,CString *dest, int *fcount,CString *dest2, int *dcount)
{
   WIN32_FIND_DATA ffd;
   HANDLE hFind = INVALID_HANDLE_VALUE;
   int oldCount;
   // Prepare string for use with FindFile functions.  First, copy the
   // string to a buffer, then append '\*' to the directory name.

   CString newfolder = folder+_T("\\*");
   hFind = FindFirstFile(newfolder, &ffd);

   if (hFind != INVALID_HANDLE_VALUE) 
   {
   
   // List all files in the directory

   do
   {
	  if (fcount[0]>=maxCount) break;

      if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
      {
	  if (ffd.cFileName[0]!='.'&&ffd.cFileName[1]!=00)
	  {
	  oldCount = fcount[0];
	  CString newsearchfolder = folder+_T("\\")+ffd.cFileName;
	  AddFilesRecursive(newsearchfolder, dest, fcount, dest2, dcount);
	  if (fcount[0]==oldCount)
	  {
		// we have an empty directory
	  dest2[dcount[0]].operator = (folder);
	  dcount[0]++;  // increment count
	  }

	  } 

      //m_listbox.AddString(ffd.cFileName);
      }
      else
      {
	  dest[fcount[0]].operator = (folder+_T("\\")+ffd.cFileName);  // set CString on array!
	  fcount[0]++;  // increment count

      }


   }
   while (FindNextFile(hFind, &ffd) != 0);

   }  // end of if hFind != INVALID_HANDLE_VALUE

   FindClose(hFind);


}


void CFolderCompareDlg::OnButton4() 
{
	// TODO: Add your control notification handler code here
const int MaxText = 9000;
char* text = new char[MaxText];
GetDlgItem(IDC_EDIT3)->GetWindowText(text,MaxText);
if (text[0]==0) return;

WriteTextToFile(text);
}

void CFolderCompareDlg::OnButton5() 
{
	// TODO: Add your control notification handler code here
	
}
