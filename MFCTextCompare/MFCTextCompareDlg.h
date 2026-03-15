
// MFCTextCompareDlg.h: 头文件
//

#pragma once
#include <vector>
#include <algorithm>
#include <iostream>

// CMFCTextCompareDlg 对话框
class CMFCTextCompareDlg : public CDialogEx
{
// 构造
public:
	CMFCTextCompareDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCTEXTCOMPARE_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CEdit txt_src;
	CEdit txt_dest;
	CEdit txt_result;
	afx_msg void OnBnClickedButtonCleansrc();
	afx_msg void OnBnClickedButtonCleandest();
	afx_msg void OnBnClickedButtonCompare();
	void Debug_list(std::vector<CString> Error);
	std::vector<CString> SplitLines(const CString& str);
	std::vector<CString> diffStrings(const CString& original, const CString& target);
};
