#include <iostream>
#include <string>
#include <regex>
#include <set>
#include <windows.h> // 必须引入，用于 ShellExecute
#include <cpr/cpr.h>

using namespace std;

// 🔴 1. 在这里填入你的 Cookie
const string MY_COOKIE = "cms_token=ed1c6aa91aa540bca663a43d2526ace2; JSESSIONID=CCAE8F0F89EE31CA095BD0DA13BB944D; cms_accessToken=e31f658674f8448b81e8c8e450943aee; cms_refreshToken=6e85dee919a7490791f34d316eb134eb";

// 🔴 2. 在这里粘贴你的 PotPlayer 绝对路径！
// 注意：
// (1) 路径里的单斜杠 \ 必须改成双斜杠 \\ （这是C++的转义规则）
// (2) 如果你复制的路径带了双引号，请去掉首尾的双引号
// 例如: "C:\\Program Files\\DAUM\\PotPlayer\\PotPlayerMini64.exe"
const string POTPLAYER_PATH = "D:\\app\\potplayer\\PotPlayerMini64.exe"; 


// ==========================================
// 📋 读取剪贴板
// ==========================================
string GetClipboardText() {
    if (!OpenClipboard(nullptr)) return "";
    HANDLE hData = GetClipboardData(CF_TEXT);
    if (hData == nullptr) {
        CloseClipboard();
        return "";
    }
    char* pszText = static_cast<char*>(GlobalLock(hData));
    string text = "";
    if (pszText != nullptr) text = pszText;
    GlobalUnlock(hData);
    CloseClipboard();
    return text;
}

// ==========================================
// ▶️ 核心修改：直接运行 PotPlayer EXE
// ==========================================
void PlayUrlInPotPlayer(string url) {
    if (url.empty()) {
        cout << "❌ 剪贴板为空，请先复制链接！" << endl;
        return;
    }
    
    // 简单的过滤，防止把垃圾文字传给播放器
    if (url.find("http") == string::npos) {
        cout << "⚠️ 剪贴板里的内容看起来不像链接，已取消播放。" << endl;
        cout << "内容: " << url << endl;
        return;
    }

    cout << "🚀 正在启动 PotPlayer..." << endl;
    cout << "播放目标: " << url << endl;

    // 使用 ShellExecuteA 这是一个 Windows 原生 API
    // 参数说明：
    // NULL: 父窗口
    // "open": 动作（打开）
    // POTPLAYER_PATH.c_str(): 要运行的程序路径
    // url.c_str(): 传给程序的参数（也就是视频链接）
    // NULL: 默认目录
    // SW_SHOWNORMAL: 正常显示窗口
    HINSTANCE result = ShellExecuteA(NULL, "open", POTPLAYER_PATH.c_str(), url.c_str(), NULL, SW_SHOWNORMAL);

    // 检查是否启动成功 (返回值大于32表示成功)
    if ((long long)result <= 32) {
        cout << "❌ 启动失败！请检查代码最上方的 POTPLAYER_PATH 是否填写正确！" << endl;
        cout << "当前填写路径: " << POTPLAYER_PATH << endl;
    }
}

int main() {
    system("chcp 65001 > nul");

    while (true) {
        system("cls");
        cout << "========================================" << endl;
        cout << "🎬 雷鲸看片神器 V4.1 (本地路径修复版)" << endl;
        cout << "========================================" << endl;
        cout << " [1] 输入关键词搜索" << endl;
        cout << " [p] 播放剪贴板里的链接" << endl;
        cout << " [exit] 退出" << endl;
        cout << "----------------------------------------" << endl;
        
        cout << "请选择功能或输入关键词: ";
        string input;
        getline(cin, input);

        if (input.empty()) continue;
        if (input == "exit") break;

        // 🟢 播放功能
        if (input == "p" || input == "P") {
            string clipText = GetClipboardText();
            PlayUrlInPotPlayer(clipText);
            system("pause");
            continue;
        }

        // 🔵 搜索功能
        string keyword = input;
        cout << "\n正在搜索 [" << keyword << "]..." << endl;

        cpr::Response res = cpr::Get(
            cpr::Url{"https://www.leijing1.com/search"},
            cpr::Parameters{{"keyword", keyword}},
            cpr::Header{
                {"User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/122.0.0.0 Safari/537.36"},
                {"Cookie", MY_COOKIE}
            }
        );

        if (res.status_code == 200) {
            string html = res.text;
            regex link_pattern(R"((https://cloud\.189\.cn/t/[a-zA-Z0-9]+)(.*?)(访问码.?：.?([a-zA-Z0-9]{4}))?)");
            set<string> unique_links;
            smatch matches;
            string::const_iterator searchStart(html.cbegin());
            int count = 0;
            string first_url = "";

            while (regex_search(searchStart, html.cend(), matches, link_pattern)) {
                string url = matches[1].str();
                if (unique_links.count(url)) {
                    searchStart = matches.suffix().first; continue; 
                }
                unique_links.insert(url);
                count++;
                
                string code = matches[4].str();
                cout << "[" << count << "] 链接: " << url;
                if (!code.empty()) cout << "  🔑 访问码: " << code;
                cout << endl;

                if (count == 1) first_url = url;
                searchStart = matches.suffix().first;
            }

            if (count > 0) {
                cout << "\n🚀 是否打开第 1 个链接? (y/n): ";
                string choice;
                getline(cin, choice);
                if (choice == "y" || choice == "Y") {
                    string cmd = "start " + first_url;
                    system(cmd.c_str());
                    cout << "\n💡 复制真实链接后，按 'p' 即可调用 PotPlayer 播放！" << endl;
                }
            } else {
                cout << "⚠️ 未找到资源。" << endl;
            }
        }
        cout << "\n----------------------------------------" << endl;
        system("pause");
    }
    return 0;
}