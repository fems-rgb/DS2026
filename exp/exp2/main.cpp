// 实验二：Huffman 文本编解码
// 统计字母频数，用完全二叉堆每次取最小两棵树合并建 Huffman 树，再编码和解码
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <cstdio>
#include "mystl/bintree.h"
#include "mystl/pq_complheap.h"
#include "mystl/bitmap.h"

using std::string;

// 树结点里面放的数据：字母和权值（频数）
struct HuffNode {
    char ch;
    long long weight;
};

// 优先队列的比较器：权值大的排在下面，这样堆顶就是权值最小的
struct NodeCompare {
    bool operator()(BinNode<HuffNode>* a, BinNode<HuffNode>* b) const {
        return a->data.weight > b->data.weight;
    }
};

// 根据 26 个字母的频数建 Huffman 树，返回根结点
BinNode<HuffNode>* buildHuffmanTree(long long freq[26]) {
    PQ_ComplHeap<BinNode<HuffNode>*, NodeCompare> heap;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            HuffNode d;
            d.ch = (char)('a' + i);
            d.weight = freq[i];
            heap.insert(new BinNode<HuffNode>(d));
        }
    }
    if (heap.size() == 0) return 0;          // 空语料
    if (heap.size() == 1) return heap.delMax();

    while (heap.size() > 1) {
        BinNode<HuffNode>* a = heap.delMax();   // 权值最小
        BinNode<HuffNode>* b = heap.delMax();   // 次小
        HuffNode d;
        d.ch = 0;
        d.weight = a->data.weight + b->data.weight;
        BinNode<HuffNode>* parent = new BinNode<HuffNode>(d);
        parent->lc = a; a->parent = parent;
        parent->rc = b; b->parent = parent;
        heap.insert(parent);
    }
    return heap.delMax();
}

// 递归生成码表：向左走记 0，向右走记 1
void generateCode(BinNode<HuffNode>* x, string cur, string code[26]) {
    if (!x) return;
    if (!x->lc && !x->rc) {                  // 到了叶子
        if (x->data.ch) code[x->data.ch - 'a'] = cur.empty() ? string("0") : cur;
        return;
    }
    generateCode(x->lc, cur + "0", code);
    generateCode(x->rc, cur + "1", code);
}

// 统计一段文字中 A-Z 的频数（大小写统一成小写）
void countFrequency(const string& text, long long freq[26]) {
    for (int i = 0; i < 26; i++) freq[i] = 0;
    for (size_t k = 0; k < text.size(); k++) {
        unsigned char c = text[k];
        if (isalpha(c)) freq[tolower(c) - 'a']++;
    }
}

// 把文字编码成 0/1 位串；遇到码表里没有的字母就返回 false
bool encodeText(const string& text, string code[26], string& bits, string& filtered) {
    bits = "";
    filtered = "";
    for (size_t k = 0; k < text.size(); k++) {
        unsigned char c = text[k];
        if (isalpha(c)) {
            int index = tolower(c) - 'a';
            if (code[index].empty()) return false;
            filtered += (char)('a' + index);
            bits += code[index];
        }
    }
    return true;
}

// 解码：从根开始按位往下走，到叶子输出字母再回到根
string decodeBits(const string& bits, BinNode<HuffNode>* root) {
    string result = "";
    if (!root) return result;
    if (!root->lc && !root->rc) {            // 只有一个字母
        for (size_t i = 0; i < bits.size(); i++) result += root->data.ch;
        return result;
    }
    BinNode<HuffNode>* x = root;
    for (size_t i = 0; i < bits.size(); i++) {
        x = (bits[i] == '0') ? x->lc : x->rc;
        if (x && !x->lc && !x->rc) {
            result += x->data.ch;
            x = root;
        }
    }
    return result;
}

// 打印码表：每行“字母 频数 码字”
void printCodeTable(long long freq[26], string code[26]) {
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0)
            std::cout << (char)('a' + i) << " " << freq[i] << " " << code[i] << "\n";
    }
}

// 用一组频数演示：建树、打印码表、编码、解码
void demoWithFreq(long long freq[26], const string& toEncode) {
    BinNode<HuffNode>* root = buildHuffmanTree(freq);
    if (!root) { std::cout << "空语料\n"; return; }

    string code[26];
    for (int i = 0; i < 26; i++) code[i] = "";
    generateCode(root, "", code);
    printCodeTable(freq, code);

    string bits, filtered;
    if (!encodeText(toEncode, code, bits, filtered)) {
        std::cout << "码表未收录\n";
        return;
    }
    // 用位图保存位串
    Bitmap bitmap((int)bits.size() + 8);
    for (size_t i = 0; i < bits.size(); i++) if (bits[i] == '1') bitmap.set((Rank)i);
    string recovered = "";
    for (size_t i = 0; i < bits.size(); i++) recovered += bitmap.test((Rank)i) ? '1' : '0';

    std::cout << "编码位串：" << recovered << "\n";
    std::cout << "有效位数：" << bits.size() << "\n";
    std::cout << "解码文本：" << decodeBits(recovered, root) << "\n";
}

// 读整份文件
string readWholeFile(const string& path) {
    std::ifstream fin(path.c_str(), std::ios::binary);
    if (!fin.is_open()) return "";
    std::ostringstream ss;
    ss << fin.rdbuf();
    return ss.str();
}

// 读演讲参考频数（26 行，每行“字母 频数”）
bool readAvalonFreq(const string& path, long long freq[26]) {
    std::ifstream fin(path.c_str());
    if (!fin.is_open()) return false;
    for (int i = 0; i < 26; i++) freq[i] = 0;
    char ch;
    long long f;
    while (fin >> ch >> f) {
        if (ch >= 'a' && ch <= 'z') freq[ch - 'a'] = f;
    }
    return true;
}

int main(int argc, char** argv) {
    // 小样例 aaabbc，编码 aaabbc
    long long f1[26] = {0};
    f1['a' - 'a'] = 3; f1['b' - 'a'] = 2; f1['c' - 'a'] = 1;
    demoWithFreq(f1, "aaabbc");

    // 单字母 aaaa，编码 aa
    long long f2[26] = {0};
    f2['a' - 'a'] = 4;
    demoWithFreq(f2, "aa");

    // 空语料
    long long f3[26] = {0};
    demoWithFreq(f3, "");

    // 演讲参考频数：编码 Dream! 应解码为 dream
    long long fa[26];
    if (readAvalonFreq("exp/exp2/data/avalon_frequencies.txt", fa)) {
        BinNode<HuffNode>* root = buildHuffmanTree(fa);
        string code[26];
        for (int i = 0; i < 26; i++) code[i] = "";
        generateCode(root, "", code);
        printCodeTable(fa, code);
        long long total = 0, payload = 0;
        for (int i = 0; i < 26; i++) { total += fa[i]; payload += fa[i] * (long long)code[i].size(); }
        std::cout << "总计 " << total << " 个字母，有效载荷 " << payload << " 位\n";
        string bits, filtered;
        if (encodeText("Dream!", code, bits, filtered)) {
            std::cout << "编码位串：" << bits << "\n";
            std::cout << "解码文本：" << decodeBits(bits, root) << "\n";
        }
    }

    // 练习语料
    string corpus = readWholeFile("exp/exp2/data/training_letters.txt");
    if (!corpus.empty()) {
        long long fc[26];
        countFrequency(corpus, fc);
        BinNode<HuffNode>* root = buildHuffmanTree(fc);
        string code[26];
        for (int i = 0; i < 26; i++) code[i] = "";
        generateCode(root, "", code);
        printCodeTable(fc, code);
        string bits, filtered;
        encodeText(corpus, code, bits, filtered);
        std::cout << "有效位数：" << bits.size() << "\n";
        std::cout << "解码文本：" << decodeBits(bits, root) << "\n";
    }

    // 自定义输入：exp2 语料文件 待编码文本文件
    if (argc >= 3) {
        string corpus2 = readWholeFile(argv[1]);
        string text = readWholeFile(argv[2]);
        long long fc[26];
        countFrequency(corpus2, fc);
        BinNode<HuffNode>* root = buildHuffmanTree(fc);
        if (!root) return 0;
        string code[26];
        for (int i = 0; i < 26; i++) code[i] = "";
        generateCode(root, "", code);
        string bits, filtered;
        if (encodeText(text, code, bits, filtered)) {
            std::cout << "编码位串：" << bits << "\n";
            std::cout << "有效位数：" << bits.size() << "\n";
            std::cout << "解码文本：" << decodeBits(bits, root) << "\n";
        }
    }
    return 0;
}
