
// DeformProcDlg.h : header file
//

#pragma once
#include "afxwin.h"


// CDeformProcDlg dialog
class CDeformProcDlg : public CDialogEx
{
// Construction
public:
	CDeformProcDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_DEFORMPROC_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	double my_abs(double);

	double areas(double x1, double y1, double x2, double y2, double x3, double y3)
	{
		double A2;
		A2 = x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2);
		return (0.5 * A2);
	}
	CEdit txt_X3;
	CEdit txt_Y3;
	CEdit txt_X4;
	CEdit txt_Y4;
	CEdit txt_X5;
	CEdit txt_Y5;
	CEdit txt_X6;
	CEdit txt_Y6;
	CEdit txt_X1;
	CEdit txt_Y1;
	CEdit txt_XY1;
	CEdit txt_X2;
	CEdit txt_Y2;
	CEdit txt_XY2;
	CEdit txt_XStress3;
	CEdit txt_YStress3;
	CEdit txt_XYStress3;
	CEdit txt_XStress4;
	CEdit txt_YStress4;
	CEdit txt_XYStress4;
};
