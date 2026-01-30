
// TestMFCAppDlg.cpp : implementation file
//

// This project is a simple Dialog based application. It's purpose is nothing
// more than to prove knowledge of Visual C++. I have been developing applications
// in Visual C++ since 1995. Back then, we didn't have cloudbased repositories
// nor did we keep samples of our employers' proprietary code. As a rule, I do
// not share any code I have developed for a client with anyone except the client
// unless the client grants permission to do so. Consequently, all of my coding
// examples have been developed AS samples, to educate the students I tutor, or
// as examples in books I have written. This means that these samples are smaller
// in size than most corporate solutions.
//
// This specific example was developed only because several prospective clients
// have required that I provide a sample of code written in Visual C++. This simple
// example allows the user to enter two fractions and select an operation. It
// performs the operation on the two fractions and displays the result as a
// fraction. Along the way, it converts each fraction to its smallest denominator
// equivalent, then it normalizes the two fractions to have the same least common
// denominator, and then it performs the operation. Upon computing the result,
// it converts the result to its smallest denominator form before displaying it.
//
// The LCD and GCD functions to implement this are my own and may be found in
// Math.cpp.
//
// Stephen DeVoy

#include "pch.h"
#include "framework.h"
#include "TestMFCApp.h"
#include "TestMFCAppDlg.h"
#include "afxdialogex.h"
#include "math.h"
#include <stdio.h>
#include <tchar.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTestMFCAppDlg dialog



CTestMFCAppDlg::CTestMFCAppDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_TESTMFCAPP_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTestMFCAppDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_NUM_LEFT, leftNumeratorEdit);
	DDX_Control(pDX, IDC_EDIT_NUM_RIGHT, rightNumeratorEdit);
	DDX_Control(pDX, IDC_EDIT_NUM_RESULT, resultNumeratorEdit);
	DDX_Control(pDX, IDC_EDIT_DENOM_LEFT, leftDenominatorEdit);
	DDX_Control(pDX, IDC_EDIT_DENOM_RIGHT, rightDenominatorEdit);
	DDX_Control(pDX, IDC_EDIT_DENOM_RESULT, resultDenominatorEdit);
	DDX_Control(pDX, IDC_OPERATOR_COMBO, operatorComboBox);
	DDX_Control(pDX, IDC_BUTTON1, equalsButton);
}

BEGIN_MESSAGE_MAP(CTestMFCAppDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CTestMFCAppDlg::OnBnClickedButton1)
END_MESSAGE_MAP()


// CTestMFCAppDlg message handlers

BOOL CTestMFCAppDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	operatorComboBox.AddString(_T("+"));
	operatorComboBox.AddString(_T("-"));
	operatorComboBox.AddString(_T("x"));
	operatorComboBox.AddString(_T("/"));

	operatorComboBox.SetWindowText(_T("+"));

	editFont.CreateFont(
		28,                         // nHeight
		0,                          // nWidth
		0,                          // nEscapement
		0,                          // nOrientation
		FW_BOLD,					// nWeight (e.g., FW_BOLD for bold)
		FALSE,                      // bItalic
		FALSE,                      // bUnderline
		0,                          // cStrikeOut
		ANSI_CHARSET,               // nCharSet
		OUT_DEFAULT_PRECIS,         // nOutPrecision
		CLIP_DEFAULT_PRECIS,        // nClipPrecision
		DEFAULT_QUALITY,            // nQuality
		DEFAULT_PITCH | FF_SWISS,   // nPitchAndFamily
		_T("Arial")                 // lpszFaceName
	);

	leftNumeratorEdit.SetFont(&editFont);
	rightNumeratorEdit.SetFont(&editFont);
	resultNumeratorEdit.SetFont(&editFont);
	leftDenominatorEdit.SetFont(&editFont);
	rightDenominatorEdit.SetFont(&editFont);
	resultDenominatorEdit.SetFont(&editFont);

	operatorComboBox.SetFont(&editFont);

	equalsButton.SetFont(&editFont);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CTestMFCAppDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CTestMFCAppDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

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
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CTestMFCAppDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTestMFCAppDlg::OnBnClickedButton1()
{
	// TODO: Add your control notification handler code here

	CString leftNumeratorText, leftDenominatorText;
	CString rightNumeratorText, rightDenominatorText;

	leftNumeratorEdit.GetWindowTextW(leftNumeratorText);
	leftDenominatorEdit.GetWindowTextW(leftDenominatorText);

	rightNumeratorEdit.GetWindowTextW(rightNumeratorText);
	rightDenominatorEdit.GetWindowTextW(rightDenominatorText);

	long leftNumerator = _tstol(leftNumeratorText);
	long leftDenominator = _tstol(leftDenominatorText);
	long rightNumerator = _tstol(rightNumeratorText);
	long rightDenominator = _tstol(rightDenominatorText);

	if (leftDenominator == 0L) {
		AfxMessageBox(L"Left denominator is 0.");
		return;
	}

	if (rightDenominator == 0L) {
		AfxMessageBox(L"Right denominator is 0.");
		return;
	}

	long gcd = Math::gcd(leftNumerator, leftDenominator);

	leftNumerator /= gcd;
	leftDenominator /= gcd;

	gcd = Math::gcd(rightNumerator, rightDenominator);

	rightNumerator /= gcd;
	rightDenominator /= gcd;

	long leastCommonMultiple = Math::lcm(leftDenominator, rightDenominator);

	if (leastCommonMultiple == 0L) {
		AfxMessageBox(L"Least common denominator is too large.");
		return;
	}

	long newLeftNumerator = Math::numeratorGivenLCM(leftNumerator, leftDenominator, leastCommonMultiple);
	long newRightNumerator = Math::numeratorGivenLCM(rightNumerator, rightDenominator, leastCommonMultiple);

	wchar_t buffer[32];

	swprintf_s(buffer, sizeof(buffer) / sizeof(buffer[0]), L"%ld", newLeftNumerator);
	leftNumeratorEdit.SetWindowTextW(buffer);

	swprintf_s(buffer, sizeof(buffer) / sizeof(buffer[0]), L"%ld", newRightNumerator);
	rightNumeratorEdit.SetWindowTextW(buffer);

	swprintf_s(buffer, sizeof(buffer) / sizeof(buffer[0]), L"%ld", leastCommonMultiple);
	leftDenominatorEdit.SetWindowTextW(buffer);
	rightDenominatorEdit.SetWindowTextW(buffer);

	CString operation;
	
	operatorComboBox.GetWindowTextW(operation);

	TCHAR firstChar = (!operation.IsEmpty()) ? operation[0] : '\0';
	long numerator = 0, denominator = 0;

	switch (firstChar) {
	case _T('+'):
		numerator = newLeftNumerator + newRightNumerator;
		denominator = leastCommonMultiple;
		break;
	case _T('-'):
		numerator = newLeftNumerator - newRightNumerator;
		denominator = leastCommonMultiple;
		break;
	case _T('x'):
		numerator = newLeftNumerator * newRightNumerator;
		denominator = leastCommonMultiple * leastCommonMultiple;
		break;
	case _T('/'):
		numerator = newLeftNumerator * leastCommonMultiple;
		denominator = leastCommonMultiple * leastCommonMultiple;
		break;
	}

	gcd = Math::gcd(numerator, denominator);
	numerator /= gcd;
	denominator /= gcd;

	swprintf_s(buffer, sizeof(buffer) / sizeof(buffer[0]), L"%ld", numerator);
	resultNumeratorEdit.SetWindowTextW(buffer);

	swprintf_s(buffer, sizeof(buffer) / sizeof(buffer[0]), L"%ld", denominator);
	resultDenominatorEdit.SetWindowTextW(buffer);
}
