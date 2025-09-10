// main.cpp
// プロジェクト名: 83Converter
// Visual Studio 2022 でコンソールアプリとしてビルドしてください。
// 使い方: 実行してファイル名（任意の文字列）を入力すると 8.3 形式に変換して表示します。

#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>
#include <unordered_set>

// 許可される文字（MS-DOS / FAT の伝統的な許可文字の集合に基づく）
static const std::unordered_set<char> allowed_chars = {
    '$','%','\'','-','_','@','~','`','!','(',')','{','}','^','#','&'
    // 英数字は許可（チェックは個別に）
};

// 文字が ASCII 英字か判定（A-Z,a-z）
inline bool is_ascii_alpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// 文字が ASCII 数字か判定
inline bool is_ascii_digit(char c) {
    return (c >= '0' && c <= '9');
}

// 文字が許可される 8.3 の文字か判定（英大文字、数字、許可特殊文字）
bool is_allowed_83_char(char c) {
    if (is_ascii_alpha(c) || is_ascii_digit(c)) return true;
    if (allowed_chars.find(c) != allowed_chars.end()) return true;
    return false;
}

// ASCII 文字を大文字化（非 ASCII はそのまま返す）
char to_upper_ascii(char c) {
    if (c >= 'a' && c <= 'z') return char(c - 'a' + 'A');
    return c;
}

// トリム（前後の空白を削除）
static inline std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    if (start == s.size()) return "";
    size_t end = s.size() - 1;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end]))) --end;
    return s.substr(start, end - start + 1);
}

// 入力に対して 8.3 形式に変換する関数
std::string convert_to_83(const std::string& input_raw) {
    // 1. 前後の空白を削除
    std::string input = trim(input_raw);

    // 2. 末尾の '.' を取り除く（Windows のファイル名ルールに倣う）
    while (!input.empty() && input.back() == '.') input.pop_back();

    // 3. 最後の '.' を拡張子の区切りとする
    std::string name_part;
    std::string ext_part;
    size_t last_dot = input.find_last_of('.');
    if (last_dot == std::string::npos) {
        name_part = input;
        ext_part.clear();
    }
    else {
        name_part = input.substr(0, last_dot);
        ext_part = input.substr(last_dot + 1);
    }

    // 4. 名前側の処理: ドットが含まれている場合はそれらを '_' に置換（すでに分割済みだが念のため）
    std::replace(name_part.begin(), name_part.end(), '.', '_');

    // 5. 各部分の各文字を確認して変換（大文字化・無効文字は '_' に置換）
    auto process_field = [](const std::string& field, size_t max_len) -> std::string {
        std::string out;
        out.reserve(std::min(field.size(), max_len));
        for (unsigned char uc : field) {
            // ASCII 範囲外は無効とみなす（下線に置換）
            if (uc < 0x20 || uc >= 0x80) {
                out.push_back('_');
                if (out.size() >= max_len) break;
                continue;
            }
            char c = static_cast<char>(uc);
            // 大文字化
            c = to_upper_ascii(c);
            // 許可文字か判定
            if (is_allowed_83_char(c)) {
                out.push_back(c);
            }
            else {
                // スペースやその他の無効なものは '_' に置換
                out.push_back('_');
            }
            if (out.size() >= max_len) break;
        }
        return out;
        };

    std::string name_out = process_field(name_part, 8);
    std::string ext_out = process_field(ext_part, 3);

    // 6. 名前部分が空になる場合のフォールバック
    if (name_out.empty()) {
        name_out = "UNTITLED"; // 既定の代替名（8文字以内）
    }

    // 7. 最終組み立て
    if (!ext_out.empty()) {
        return name_out + "." + ext_out;
    }
    else {
        return name_out;
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cout << "入力文字列を MS-DOS 8.3 形式に変換します。終了するには Ctrl+C してください。\n";
    std::string line;
    while (true) {
        std::cout << "\n変換したい文字列: ";
        if (!std::getline(std::cin, line)) break;
        std::string result = convert_to_83(line);
        std::cout << "8.3 形式 -> " << result << "\n";
    }

    return 0;
}
