// FolderCompareDlg.h : header file
//

#if !defined(AFX_FOLDERCOMPAREDLG_H__FBBA15FE_41D0_4A40_8D16_6188A99A773E__INCLUDED_)
#define AFX_FOLDERCOMPAREDLG_H__FBBA15FE_41D0_4A40_8D16_6188A99A773E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CFolderCompareDlg dialog

class CFolderCompareDlg : public CDialog
{
// Construction
public:
	CFolderCompareDlg(CWnd* pParent = NULL);	// standard constructor

	void AddFilesRecursive(CString folder,CString *dest, int *fcount,CString *dest2, int *dcount);
// Dialog Data
	//{{AFX_DATA(CFolderCompareDlg)
	enum { IDD = IDD_FOLDERCOMPARE_DIALOG };
	CEdit	m_edit2;
	CEdit	m_edit1;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFolderCompareDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CFolderCompareDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnButton1();
	afx_msg void OnButton2();
	afx_msg void OnButton3();
	afx_msg void OnButton4();
	afx_msg void OnButton5();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FOLDERCOMPAREDLG_H__FBBA15FE_41D0_4A40_8D16_6188A99A773E__INCLUDED_)
