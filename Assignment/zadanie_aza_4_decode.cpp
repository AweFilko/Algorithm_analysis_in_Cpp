#include <iostream>
#include <fstream>
#include <vector>
#include <bitset>
#include <unordered_map>
#include <memory>
#include <queue>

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
            pq.push(std::make_shared<HuffmanNode>(static_cast<char>(i), frequencies[i]));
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
    std::shared_ptr<HuffmanNode> getRoot() const { return root; }

    std::string encodeString(const std::string &text) {
        std::string result;
        for (char c : text) result += codes.at(c);
        return result;
    }
};

std::vector<unsigned> readHeader(std::ifstream &in);

std::string readBitstream(std::ifstream &in, size_t dataBytes, unsigned padding);

void decodeFileToFile(const std::string &compressedFile, const std::string &outputFile);

int main() {
    std::string compressed_file = "test_comp.txt";
    std::string decoded_file = "test_uncomp.txt";

    decodeFileToFile(compressed_file, decoded_file);

    return 0;
}

std::vector<unsigned> readHeader(std::ifstream &in) {
    std::vector<unsigned> freq(256);
    for (int i = 0; i < 256; ++i) {
        unsigned f;
        in.read(reinterpret_cast<char*>(&f), sizeof(f));
        freq[i] = f;
    }
    return freq;
}

std::string readBitstream(std::ifstream &in, size_t dataBytes, unsigned padding) {
    std::string bitstream;
    for (size_t i = 0; i < dataBytes; ++i) {
        unsigned char byte;
        in.read(reinterpret_cast<char*>(&byte), 1);
        std::bitset<8> bits(byte);
        bitstream += bits.to_string();
    }
    if (padding > 0) bitstream.erase(bitstream.end() - padding, bitstream.end());
    return bitstream;
}

void decodeFileToFile(const std::string &compressedFile, const std::string &outputFile) {
    std::ifstream in(compressedFile, std::ios::binary);
    if (!in) { std::cerr << "Error opening file\n"; return; }

    std::vector<unsigned> freq(256);
    for (int i = 0; i < 256; ++i) {
        unsigned f;
        in.read(reinterpret_cast<char*>(&f), sizeof(f));
        freq[i] = f;
    }

    HuffmanCoder coder;
    coder.buildTree(freq);

    in.seekg(0, std::ios::end);
    size_t fileSize = in.tellg();
    size_t dataBytes = fileSize - 1024 - 1; 
    in.seekg(1024, std::ios::beg);

    in.seekg(-1, std::ios::end);
    unsigned char padding;
    in.read(reinterpret_cast<char*>(&padding), 1);

    in.seekg(1024, std::ios::beg);
    std::string bitstream;
    for (size_t i = 0; i < dataBytes; ++i) {
        unsigned char byte;
        in.read(reinterpret_cast<char*>(&byte), 1);
        std::bitset<8> bits(byte);
        bitstream += bits.to_string();
    }
    if (padding > 0) bitstream.erase(bitstream.end() - padding, bitstream.end());

    std::ofstream out(outputFile, std::ios::binary);
    if (!out) { std::cerr << "Error opening output file\n"; return; }

    std::shared_ptr<HuffmanNode> current = coder.getRoot();
    for (char bit : bitstream) {
        if (bit == '0') current = current->left;
        else current = current->right;

        if (current->isLeaf()) {
            out.put(current->data);
            current = coder.getRoot();
        }
    }

    std::cout << "Decoded successfully into: " << outputFile << "\n";
}
