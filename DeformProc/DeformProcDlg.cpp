
// DeformProcDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DeformProc.h"
#include "DeformProcDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CDeformProcDlg dialog



CDeformProcDlg::CDeformProcDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDeformProcDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDeformProcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, txt_X3);
	DDX_Control(pDX, IDC_EDIT2, txt_Y3);
	DDX_Control(pDX, IDC_EDIT3, txt_X4);
	DDX_Control(pDX, IDC_EDIT4, txt_Y4);
	DDX_Control(pDX, IDC_EDIT5, txt_X1);
	DDX_Control(pDX, IDC_EDIT6, txt_Y1);
	DDX_Control(pDX, IDC_EDIT7, txt_XY1);
	DDX_Control(pDX, IDC_EDIT8, txt_X2);
	DDX_Control(pDX, IDC_EDIT9, txt_Y2);
	DDX_Control(pDX, IDC_EDIT10, txt_XY2);
	DDX_Control(pDX, IDC_EDIT11, txt_X5);
	DDX_Control(pDX, IDC_EDIT12, txt_Y5);
	DDX_Control(pDX, IDC_EDIT13, txt_X6);
	DDX_Control(pDX, IDC_EDIT14, txt_Y6);
	DDX_Control(pDX, IDC_EDIT15, txt_XStress3);
	DDX_Control(pDX, IDC_EDIT16, txt_YStress3);
	DDX_Control(pDX, IDC_EDIT17, txt_XYStress3);
	DDX_Control(pDX, IDC_EDIT18, txt_XStress4);
	DDX_Control(pDX, IDC_EDIT19, txt_YStress4);
	DDX_Control(pDX, IDC_EDIT20, txt_XYStress4);

}

BEGIN_MESSAGE_MAP(CDeformProcDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDOK, &CDeformProcDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CDeformProcDlg message handlers

BOOL CDeformProcDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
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

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CDeformProcDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CDeformProcDlg::OnPaint()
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
HCURSOR CDeformProcDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


double CDeformProcDlg::my_abs(double a){
	double b;
	if (a > 0 || a == 0){b = a;}
	else b = -a;
	return b;
	
}

void CDeformProcDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	//CDialogEx::OnOK();
	const double T = 1000;   //设定常数项
	const double E = 30000000;
	const double nou = 0.3;
	const double t = 1;
	const int dy_n = 4; //系统单元总数
	const int jd_n = 6; //系统节点总数
	const int jd_n2 = 2 * jd_n;
	const int dy_jdn = 3; //单元含有的节点数
	double jd_x[100]; //节点坐标变量[节点号]
	double jd_y[100];
	double jd_z[100];
	double dy_jd_x[dy_n + 1][dy_jdn]; //单元的节点坐标变量[单元号*节点号]
	double dy_jd_y[dy_n + 1][dy_jdn];
	double dy_jd_z[dy_n + 1][dy_jdn];
	double A[dy_n + 1]; //单元面积[单元号]
	double K_e[jd_n2 + 1][jd_n2 + 1][dy_n + 1];
	double K_ea[jd_n2 + 1][jd_n2 + 1][dy_n + 1];
	double K_ea1[jd_n2 + 1][jd_n2 + 1][dy_n + 1];
	double K_all[jd_n2 + 1][jd_n2 + 1]; //单元和整体刚度矩阵
	double F_all[jd_n2 + 1]; //整体节点载荷向量
	double d_all[jd_n2 + 1]; //整体节点位移向量
	double d_all_0[jd_n2 + 1]; //整体节点位移初值向量(用于迭代法)
	double d_dy[2 * dy_jdn + 1][dy_n + 1]; //单元节点位移向量
	double d_bj; //节点位移约束值
	double nn_a[dy_n + 1][dy_jdn]; //单元坐标系数[单元号*节点号]
	double nn_b[dy_n + 1][dy_jdn];
	double nn_c[dy_n + 1][dy_jdn];
	double DY_B[4][7][dy_n + 1]; //单元应变矩阵[3*6*单元号]
	double DY_DE[4][4]; //单元弹性矩阵[3*3]
	double DY_YL[4][dy_n + 1]; //单元应力矩阵[3*3]
	double n_max = 10000000000; //用于修正刚度方程的大数
	//int n_num = 6; //用于控制迭代次数(迭代法用)
	double n_min = 0.001;
	double n_min1 = 0.00000001;
	char buf[40];
	int ii = 0, jj = 0, kk = 0;
	double ff1, ff2;
	int mm1;
	double ss[4];
	double ss1[jd_n2 + 1][jd_n2 + 1];

	//C  定义已知条件
	const int dy_jd[dy_n + 1][dy_jdn] = {
		{ 0, 0, 0 },
		{ 1, 6, 2 },
		{ 1, 5, 6 },
		{ 5, 3, 6 },
		{ 5, 4, 3 }
	};

	for (int j = 0; j <= jd_n2; j++){
		F_all[j] = 0;
		d_all[j] = 10000;
	}

	jd_x[1] = 0; jd_x[2] = 0; jd_x[3] = 20; jd_x[4] = 20; jd_x[5] = 10; jd_x[6] = 10;//节点位置
	jd_y[1] = 0; jd_y[2] = 10; jd_y[3] = 10; jd_y[4] = 0; jd_y[5] = 0; jd_y[6] = 10;
	F_all[5] = 100 * t*T / 20; F_all[6] = 0; //已知载荷
	F_all[7] = 100 * t*T / 20; F_all[8] = 0;
	d_all[1] = d_all[2] = d_all[3] = d_all[4] = 0; // 约束条件

	//D 计算相关系数
	for (int i = 1; i <= dy_n; i++)
	{
		for (int j = 0; j <= jd_n2; j++){
			for (int k = 0; k <= jd_n2; k++)
				K_e[j][k][i] = K_ea[j][k][i] = K_ea1[j][k][i] = 0;
		}
		ii = dy_jd[i][0];
		jj = dy_jd[i][1];
		kk = dy_jd[i][2];
		for (int j = 0; j < dy_jdn; j++)
		{
			mm1 = dy_jd[i][j];
			K_e[2 * j + 1][0][i] = K_e[2 * j + 2][0][i] = mm1;//用0行0列标记每列每行所属的节点号
		}
		for (int j = 1; j <= 2 * dy_jdn; j++)
			K_e[0][j][i] = K_e[j][0][i];
		for (int j = 1; j <= jd_n2; j++)
			K_ea[j][0][i] = K_e[j][0][i];
		for (int k = 1; k <= jd_n2; k++)
			K_ea[0][k][i] = K_e[0][k][i];
		dy_jd_x[i][0] = jd_x[ii]; dy_jd_y[i][0] = jd_y[ii];
		dy_jd_x[i][1] = jd_x[jj]; dy_jd_y[i][1] = jd_y[jj];
		dy_jd_x[i][2] = jd_x[kk]; dy_jd_y[i][2] = jd_y[kk];
		A[i] = areas(dy_jd_x[i][0], dy_jd_y[i][0], dy_jd_x[i][1], dy_jd_y[i][1], dy_jd_x[i][2], dy_jd_y[i][2]);
		nn_a[i][0] = dy_jd_x[i][1] * dy_jd_y[i][2] - dy_jd_x[i][2] * dy_jd_y[i][1];
		nn_a[i][1] = dy_jd_x[i][2] * dy_jd_y[i][0] - dy_jd_x[i][0] * dy_jd_y[i][2];
		nn_a[i][2] = dy_jd_x[i][0] * dy_jd_y[i][1] - dy_jd_x[i][1] * dy_jd_y[i][0];
		nn_b[i][0] = dy_jd_y[i][1] - dy_jd_y[i][2];
		nn_b[i][1] = dy_jd_y[i][2] - dy_jd_y[i][0];
		nn_b[i][2] = dy_jd_y[i][0] - dy_jd_y[i][1];
		nn_c[i][0] = dy_jd_x[i][2] - dy_jd_x[i][1];
		nn_c[i][1] = dy_jd_x[i][0] - dy_jd_x[i][2];
		nn_c[i][2] = dy_jd_x[i][1] - dy_jd_x[i][0];
		for (int j = 0; j <= 3; j++)
			for (int k = 0; k <= 3; k++)
				DY_DE[j][k] = 0;
		for (int j = 0; j <= 3; j++)
			for (int k = 0; k <= 6; k++)
				DY_B[j][k][i] = 0;
		ff1 = E / (1 - nou*nou);
		DY_DE[1][1] = ff1;
		DY_DE[1][2] = ff1 *nou;
		DY_DE[2][1] = ff1*nou;
		DY_DE[2][2] = ff1;
		DY_DE[3][3] = ff1*0.5*(1 - nou);
		ff1 = 0.5 / A[i];
		DY_B[1][1][i] = ff1*nn_b[i][0];
		DY_B[1][3][i] = ff1*nn_b[i][1];
		DY_B[1][5][i] = ff1*nn_b[i][2];
		DY_B[2][2][i] = ff1*nn_c[i][0];
		DY_B[2][4][i] = ff1*nn_c[i][1];
		DY_B[2][6][i] = ff1*nn_c[i][2];
		DY_B[3][1][i] = ff1*nn_c[i][0];
		DY_B[3][3][i] = ff1*nn_c[i][1];
		DY_B[3][5][i] = ff1*nn_c[i][2];
		DY_B[3][2][i] = ff1*nn_b[i][0];
		DY_B[3][4][i] = ff1*nn_b[i][1];
		DY_B[3][6][i] = ff1*nn_b[i][2];

		//E 构造单元刚度矩阵
		ff1 = t*E / (4 * A[i] * (1 - nou*nou));
		ff2 = 0.5 * (1 - nou);
		for (int r = 0; r <= 2; r++)
		{
			for (int s = 0; s <= 2; s++){
				K_e[2 * r + 1][2 * s + 1][i] = ff1*(nn_b[i][r] * nn_b[i][s] + ff2* nn_c[i][r] * nn_c[i][s]);
				K_e[2 * r + 2][2 * s + 1][i] = ff1*(nou*nn_c[i][r] * nn_b[i][s] + ff2* nn_b[i][r] * nn_c[i][s]);
				K_e[2 * r + 1][2 * s + 2][i] = ff1*(nou*nn_b[i][r] * nn_c[i][s] + ff2* nn_c[i][r] * nn_b[i][s]);
				K_e[2 * r + 2][2 * s + 2][i] = ff1*(nn_c[i][r] * nn_c[i][s] + ff2* nn_b[i][r] * nn_b[i][s]);
			}
		}
		for (int j = 1; j <= jd_n2; j = j + 2)//单元刚度矩阵扩阶 - 按行排序
		{
			mm1 = (int)(K_e[j][0][i] + 0.001);
			if (mm1 > 0)
			{
				for (int k = 1; k <= jd_n2; k++)
				{
					K_ea[2 * mm1 - 1][k][i] = K_e[j][k][i];
					K_ea[2 * mm1][k][i] = K_e[j + 1][k][i];

				}
			}
		}
		for (int k = 1; k <= jd_n2; k = k + 2)
		{
			mm1 = (int)(K_ea[0][k][i] + 0.001);
			if (mm1 > 0)
			{
				for (int j = 1; j <= jd_n2; j++)
				{
					K_ea1[j][2 * mm1 - 1][i] = K_ea[j][k][i];
					K_ea1[j][2 * mm1][i] = K_ea[j][k + 1][i];
				}
			}
		}
	}
	//F
	for (int j = 1; j <= jd_n2; j++)
	{
		for (int k = 1; k <= jd_n2; k++)
		{
			ff1 = 0;
			for (int i = 1; i <= dy_n; i++)
				ff1 = ff1 + K_ea1[j][k][i];
			K_all[j][k] = ff1;
		}
	}

	//------------------修正整体刚度矩阵-----------------------------
	d_bj = 0;
	for (int j = 1; j <= jd_n2; j++)
	{
		if (my_abs(d_all[j] - d_bj) < n_min)
		{
			K_all[j][j] = n_max * K_all[j][j];
			F_all[j] = K_all[j][j] * d_bj;
		}
	}
	//G 解整体刚度方程
	//------------------用高斯消元法求解整体刚度方程-----------------
	for (int k = 1; k <= jd_n2 - 1; k++)
	{
		for (int i = k + 1; i <= jd_n2; i++)
		{
			ss1[i][k] = K_all[i][k] / K_all[k][k];
			for (int j = k; j <= jd_n2; j++)
				K_all[i][j] = K_all[i][j] - ss1[i][k] * K_all[k][j];
			F_all[i] = F_all[i] - ss1[i][k] * F_all[k];
		}
	}
	for (int i = jd_n2; i >= 1; i--)
	{
		ff1 = 0;
		for (int j = i + 1; j <= jd_n2; j++)
			ff1 = ff1 + K_all[i][j] * d_all[j];
		d_all[i] = (F_all[i] - ff1) / K_all[i][i];
	}
	//H 求解单元应力
	for (int i = 1; i <= dy_n; i++)
	{
		for (int j = 0; j < dy_jdn; j++)
		{
			mm1 = dy_jd[i][j];
			d_dy[2 * j + 1][i] = d_all[2 * mm1 - 1];
			d_dy[2 * j + 2][i] = d_all[2 * mm1];
		}
	}
	for (int i = 1; i <= dy_n; i++)
	{
		for (int j = 1; j <= 3; j++){  //计算单元应变矩阵与单位位移向量之积
			ff1 = 0;
			for (int k = 1; k <= 6; k++)
				ff1 = ff1 + DY_B[j][k][i] * d_dy[k][i];
			ss[j] = ff1;
		}
		for (int j = 1; j <= 3; j++){  //计算单元弹性矩阵与上述结果向量之积
			ff1 = 0;
			for (int k = 1; k <= 3; k++)
				ff1 = ff1 + DY_DE[j][k] * ss[k];
			DY_YL[j][i] = ff1;
		}
	}
	//I 显示计算结果
	// --------------------在文本框中显示位移和应力值----------------------
	for (int j = 1; j <= jd_n2; j++){
		if (my_abs(d_all[j]) < n_min1)
			d_all[j] = 0;
	}
	for (int i = 1; i <= dy_n; i++){
		for (int j = 1; j <= 3; j++){
			if (my_abs(DY_YL[j][i]) < n_min1)
				DY_YL[j][i] = 0;
		}
	}
	CString str;
	str.Format(_T("%.6e"), d_all[5]);
	txt_X3.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[6]);
	txt_Y3.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[7]);
	txt_X4.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[8]);
	txt_Y4.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[9]);
	txt_X5.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[10]);
	txt_Y5.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[11]);
	txt_X6.SetWindowTextW(str);
	str.Format(_T("%.6e"), d_all[12]);
	txt_Y6.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[1][1]);
	txt_X1.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[2][1]);
	txt_Y1.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[3][1]);
	txt_XY1.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[1][2]);
	txt_X2.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[2][2]);
	txt_Y2.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[3][2]);
	txt_XY2.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[1][3]);
	txt_XStress3.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[2][3]);
	txt_YStress3.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[3][3]);
	txt_XYStress3.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[1][4]);
	txt_XStress4.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[2][4]);
	txt_YStress4.SetWindowTextW(str);
	str.Format(_T("%.6e"), DY_YL[3][4]);
	txt_XYStress4.SetWindowTextW(str);
}


