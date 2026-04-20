#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <memory>
#include <queue>
#include <bitset>

class HuffmanNode {
public:
    char data;
    unsigned freq;
    std::shared_ptr<HuffmanNode> left;
    std::shared_ptr<HuffmanNode> right;
    HuffmanNode(char d, unsigned f) : data(d), freq(f), left(nullptr), right(nullptr) {}
    bool isLeaf() const { return !left && !right; }
};

struct CompareNode {
    bool operator()(const std::shared_ptr<HuffmanNode> &a, const std::shared_ptr<HuffmanNode> &b) const {
        return a->freq > b->freq;
    }
};

class HuffmanCoder {
private:
    std::shared_ptr<HuffmanNode> root;
    std::unordered_map<char, std::string> codes;

    void generateCodes(std::shared_ptr<HuffmanNode> node, std::string code) {
        if (!node) return;
        if (node->isLeaf()) { codes[node->data] = code.empty() ? "0" : code; return; }
        generateCodes(node->left, code + "0");
        generateCodes(node->right, code + "1");
    }

public:
    void buildTree(const std::vector<unsigned> &frequencies) {
        std::priority_queue<std::shared_ptr<HuffmanNode>, std::vector<std::shared_ptr<HuffmanNode>>, CompareNode> pq;

        for (int i = 0; i < 256; ++i) {
            pq.push(std::make_shared<HuffmanNode>(static_cast<char>(i), frequencies[i]));  //256
        }

        while (pq.size() > 1) {
            auto left = pq.top(); pq.pop();
            auto right = pq.top(); pq.pop();
            auto parent = std::make_shared<HuffmanNode>('$', left->freq + right->freq);
            parent->left = left;
            parent->right = right;
            pq.push(parent);
        }

        root = pq.top();
        generateCodes(root, "");
    }

    const std::unordered_map<char, std::string>& getCodes() const { return codes; }

    std::string encodeString(const std::string &text) {
        std::string result;
        for (char c : text) result += codes.at(c);
        return result;
    }
};

std::vector<unsigned> count_frequencies(const std::string &filename);

void writeCompressed(const std::string &inputFile, const std::string &outputFile, HuffmanCoder &coder, const std::vector<unsigned> &freq);

int main() {
    std::string input_file = "test.txt";
    std::string output_file = "test_comp.txt";

    std::vector<unsigned> freq = count_frequencies(input_file);

    HuffmanCoder coder;
    coder.buildTree(freq);

    writeCompressed(input_file, output_file, coder, freq);

    std::cout << "File compressed successfully.\n";
    return 0;
}


std::vector<unsigned> count_frequencies(const std::string &filename) {
    std::vector<unsigned> freq(256, 0);
    std::ifstream in(filename, std::ios::binary);
    if (!in) { std::cerr << "Error opening file\n"; return freq; }
    unsigned char c;
    while (in.read(reinterpret_cast<char*>(&c), 1)) freq[c]++;
    return freq;
}

void writeCompressed(const std::string &inputFile, const std::string &outputFile, HuffmanCoder &coder, const std::vector<unsigned> &freq) {
    std::ifstream in(inputFile, std::ios::binary);
    std::ofstream out(outputFile, std::ios::binary);

    for (unsigned f : freq) {
        out.write(reinterpret_cast<const char*>(&f), sizeof(f));
    }

    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::string bitstream = coder.encodeString(content);

    size_t padding = 8 - (bitstream.size() % 8);
    if (padding == 8) padding = 0;
    for (size_t i = 0; i < padding; ++i) bitstream += '0';

    unsigned char byte = 0;
    for (size_t i = 0; i < bitstream.size(); ++i) {
        byte <<= 1;
        if (bitstream[i] == '1') byte |= 1;
        if ((i + 1) % 8 == 0) out.put(byte);
    }

    out.put(static_cast<unsigned char>(padding));
}