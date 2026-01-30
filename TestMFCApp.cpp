
// TestMFCApp.cpp : Defines the class behaviors for the application.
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

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTestMFCAppApp

BEGIN_MESSAGE_MAP(CTestMFCAppApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


// CTestMFCAppApp construction

CTestMFCAppApp::CTestMFCAppApp()
{
	// support Restart Manager
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only CTestMFCAppApp object

CTestMFCAppApp theApp;


// CTestMFCAppApp initialization

BOOL CTestMFCAppApp::InitInstance()
{
	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();


	AfxEnableControlContainer();

	// Create the shell manager, in case the dialog contains
	// any shell tree view or shell list view controls.
	CShellManager *pShellManager = new CShellManager;

	// Activate "Windows Native" visual manager for enabling themes in MFC controls
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	CTestMFCAppDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}
	else if (nResponse == -1)
	{
		TRACE(traceAppMsg, 0, "Warning: dialog creation failed, so application is terminating unexpectedly.\n");
		TRACE(traceAppMsg, 0, "Warning: if you are using MFC controls on the dialog, you cannot #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
	}

	// Delete the shell manager created above.
	if (pShellManager != nullptr)
	{
		delete pShellManager;
	}

#if !defined(_AFXDLL) && !defined(_AFX_NO_MFC_CONTROLS_IN_DIALOGS)
	ControlBarCleanUp();
#endif

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

