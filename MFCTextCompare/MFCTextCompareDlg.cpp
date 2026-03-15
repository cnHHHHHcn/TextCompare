
// MFCTextCompareDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "MFCTextCompare.h"
#include "MFCTextCompareDlg.h"
#include "afxdialogex.h"

#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMFCTextCompareDlg 对话框



CMFCTextCompareDlg::CMFCTextCompareDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFCTEXTCOMPARE_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCTextCompareDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_SRC, txt_src);
	DDX_Control(pDX, IDC_EDIT_DEST, txt_dest);
	DDX_Control(pDX, IDC_EDIT_RESULT, txt_result);
}

BEGIN_MESSAGE_MAP(CMFCTextCompareDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_CLEANSRC, &CMFCTextCompareDlg::OnBnClickedButtonCleansrc)
	ON_BN_CLICKED(IDC_BUTTON_CLEANDEST, &CMFCTextCompareDlg::OnBnClickedButtonCleandest)
	ON_BN_CLICKED(IDC_BUTTON_COMPARE, &CMFCTextCompareDlg::OnBnClickedButtonCompare)
END_MESSAGE_MAP()


// CMFCTextCompareDlg 消息处理程序

BOOL CMFCTextCompareDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CMFCTextCompareDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CMFCTextCompareDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CMFCTextCompareDlg::OnBnClickedButtonCleansrc()
{
	txt_src.SetWindowTextW(L"");
}

void CMFCTextCompareDlg::OnBnClickedButtonCleandest()
{
	txt_dest.SetWindowTextW(L"");
}

void CMFCTextCompareDlg::OnBnClickedButtonCompare()
{
	std::vector<CString> ErrorList;
	CString tmp;
	UINT src_len = 0, dest_len = 0;
	src_len = txt_src.GetWindowTextLengthW();
	dest_len = txt_dest.GetWindowTextLengthW();
	if (src_len == 0 || dest_len == 0) {
		ErrorList.push_back(L"oi~! 你是不是忘记输入文本了，生气气~。");
		Debug_list(ErrorList);
		return;
	}
	ErrorList.push_back(L"Tip:  - 代表删去字符， + 代表添加字符");
	ErrorList.push_back(L"Step 1:");
	tmp.Format(L"原始文本长度: %d  目的文本长度: %d => 长度", src_len, dest_len);
	bool RTN = (src_len == dest_len);
	if (RTN) {
		tmp.AppendFormat(L"一致");
	}else {
		tmp.AppendFormat(L"不一致");
	}
	ErrorList.push_back(tmp);
	if (RTN) {
		ErrorList.push_back(L"Step 2:");
		ErrorList.push_back(L"比较结果如下");
		Debug_list(ErrorList);
		CString src, dest, tmp_Context;
		txt_src.GetWindowTextW(src);
		txt_dest.GetWindowTextW(dest);
		std::vector<CString> src_list, dest_list;
		src_list = SplitLines(src);
		dest_list = SplitLines(dest);
		int lineSize = (src_list.size() < dest_list.size()) ? src_list.size() : dest_list.size();
		for (int lineIndex = 0; lineIndex < lineSize; lineIndex++) {
			std::vector<CString> result = diffStrings(src_list[lineIndex], dest_list[lineIndex]);
			CString tmp_Str = L"";
			for (int rtnIndex = 0; rtnIndex < result.size(); rtnIndex++) {
				tmp_Str.AppendFormat(L"%s", result[rtnIndex]);
			}
			ErrorList.push_back(tmp_Str);
		}
	}else {
		ErrorList.push_back(L"oi~！请让长度一致才能进行比较，生气气~\n");
	}
	Debug_list(ErrorList);
}

std::vector<CString> CMFCTextCompareDlg::SplitLines(const CString& str) {
	std::vector<CString> result;
	if (str.IsEmpty()) return result;

	int startPos = 0;
	int len = str.GetLength();

	while (startPos < len) {
		// 查找分隔符
		int endPos = str.Find(L"\r\n", startPos);

		CString line;
		if (endPos == -1) {
			// 没找到分隔符，说明是最后一行（或唯一一行）
			// 取从 startPos 到字符串末尾的所有内容
			line = str.Mid(startPos);
			result.push_back(line);
			break; // 处理完最后一行，退出循环
		}
		else {
			// 找到了分隔符
			int lineLen = endPos - startPos;
			line = str.Mid(startPos, lineLen);
			result.push_back(line);

			// 移动起始位置到分隔符之后
			startPos = endPos + 2;
		}
	}
	return result;
}

std::vector<CString> CMFCTextCompareDlg::diffStrings(const CString& original, const CString& target) {
	int m = original.GetLength();
	int n = target.GetLength();

	// 创建 DP 表。dp[i][j] 表示 original[0..i-1] 和 target[0..j-1] 的 LCS 长度
	// 注意：这里依然使用 STL vector 来存储 DP 表，因为 MFC 没有内置二维数组类
	std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

	// 填充 DP 表
	for (int i = 1; i <= m; i++) {
		for (int j = 1; j <= n; j++) {
			// CString 支持下标访问，但在 Unicode 模式下它返回 wchar_t
			if (original[i - 1] == target[j - 1]) {
				dp[i][j] = dp[i - 1][j - 1] + 1;
			}
			else {
				// 使用 std::max 需要包含 <algorithm>
				dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
			}
		}
	}

	// 回溯找出差异
	int i = m, j = n;
	std::vector<CString> result; // 用于存储带标记的结果 (CString 向量)

	while (i > 0 || j > 0) {
		if (i > 0 && j > 0 && original[i - 1] == target[j - 1]) {
			// 字符相同，正常添加
			// 方法：将单个 wchar_t 转换为 CString
			result.push_back(CString(original[i - 1]));
			i--;
			j--;
		}
		else if (j > 0 && (i == 0 || dp[i][j - 1] >= dp[i - 1][j])) {
			// target 中有，original 中没有 -> 插入
			// 格式： " -c " (前后加空格方便阅读，可根据需要去掉)
			CString mark = L" -";
			mark += CString(target[j - 1]);
			mark += L" ";
			result.push_back(mark);
			j--;
		}
		else if (i > 0 && (j == 0 || dp[i][j - 1] < dp[i - 1][j])) {
			// original 中有，target 中没有 -> 删除
			// 格式： " +b "
			CString mark = L" +";
			mark += CString(original[i - 1]);
			mark += L" ";
			result.push_back(mark);
			i--;
		}
	}

	// 反转结果（因为是从后往前构建的）
	reverse(result.begin(), result.end());

	return result;
}

void CMFCTextCompareDlg::Debug_list(std::vector<CString> Error)
{
	CString Data;
	for (int i = 0; i < Error.size(); i++)
		Data.AppendFormat(L"%s\r\n", Error[i]);
	txt_result.SetWindowTextW(Data);
}


/*
print("-----------欢迎使用冬奥会计时系统-------------")
time = input("请输入通过异频雷达获取的运动员成绩时间(毫秒):")
time = int(time)
print("当前通过异频雷达获得的该运动员成绩为：", time, "毫秒")
time = time / 1000
print("当前通过异频雷达获得的该运动员成绩为：", time, "秒")
time = time / 60
print("当前通过异频雷达获得的该运动员成绩为：", time, "分")
time = time / 60
print("当前通过异频雷达获得的该运动员成绩为：", time, "时")
time = time / 24
print("当前通过异频雷达获得的该运动员成绩为：", time, "天")

print("———————————欢迎使用冬奥会计时系统—————————————")
time = input("请输入通过异频雷达获取的运动员成绩时间（毫秒）：")
time = int(time)
print("当前通过异频雷达获得的该运动员成绩为：", time, "毫秒")
time = time / 1000
print("当前通过异频雷达获得的该运动员成绩为：", time, "秒")
time = time / 60
print("当前通过异频雷达获得的该运动员成绩为：", time, "分")
time = time / 60
print("当前通过异频雷达获得的该运动员成绩为：", time, "时")
time = time / 24
print("当前通过异频雷达获取的该运动员成绩为：", time, "天")
*/



