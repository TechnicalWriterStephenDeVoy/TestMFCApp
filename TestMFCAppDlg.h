
// TestMFCAppDlg.h : header file
//

#pragma once


// CTestMFCAppDlg dialog
class CTestMFCAppDlg : public CDialogEx
{
// Construction
public:
	CTestMFCAppDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TESTMFCAPP_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;
	CFont editFont;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CEdit leftNumeratorEdit;
	CEdit rightNumeratorEdit;
	CEdit resultNumeratorEdit;
	CEdit leftDenominatorEdit;
	CEdit rightDenominatorEdit;
	CEdit resultDenominatorEdit;
	CComboBox operatorComboBox;
	CButton equalsButton;
	afx_msg void OnBnClickedButton1();
};
