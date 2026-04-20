#include <iostream>
#include <queue>
#include <unordered_map>
#include <memory>    
#include <vector>    
#include <string>    



class HuffmanNode {
public:
    char data;
    unsigned freq;
    std::shared_ptr<HuffmanNode> left;
    std::shared_ptr<HuffmanNode> right;

    HuffmanNode(char d, unsigned f) {
        data = d;
        freq = f;
        left = nullptr;
        right = nullptr;
    }

    [[nodiscard]] bool isLeaf() const {
        return !left && !right;
    }
};

struct CompareNode {
    bool operator()(const std::shared_ptr<HuffmanNode> &a,
                    const std::shared_ptr<HuffmanNode> &b) const {
        return a->freq > b->freq;
    }
};


class HuffmanCoder {
private:
    std::shared_ptr<HuffmanNode> root;
    std::unordered_map<char, std::string> codes;

    void generateCodes(std::shared_ptr<HuffmanNode> node, std::string code) {
        if (!node) {
            return;
        }

        if (node->isLeaf()) {
            codes[node->data] = code.empty() ? "0" : code;
            return;
        }

        generateCodes(node->left, code + "0");
        generateCodes(node->right, code + "1");
    }

public:
    HuffmanCoder() {
        root = nullptr;
    }

    // Build Huffman Tree
    void buildTree(const std::vector<char> &characters,
                   const std::vector<unsigned> &frequencies) {
        if (characters.empty()) {
            std::cerr << "Error: No characters provided\n";
            return;
        }


        std::priority_queue<std::shared_ptr<HuffmanNode>,
                std::vector<std::shared_ptr<HuffmanNode>>,
                CompareNode> minHeap;


        for (size_t i = 0; i < characters.size(); ++i) {
            minHeap.push(std::make_shared<HuffmanNode>(characters[i], frequencies[i]));
        }


        while (minHeap.size() > 1) {
            auto left = minHeap.top();
            minHeap.pop();

            auto right = minHeap.top();
            minHeap.pop();


            auto parent = std::make_shared<HuffmanNode>('$', left->freq + right->freq);
            parent->left = left;
            parent->right = right;

            minHeap.push(parent);
        }

        root = minHeap.top();


        generateCodes(root, "");
    }


    void printCodes() const {
        if (!root) {
            std::cerr << "Error: Tree not built\n";
            return;
        }

        std::cout << "Huffman Codes:\n";
        std::cout << "=============\n";
        for (const auto &pair: codes) {
            std::cout << pair.first << ": " << pair.second << "\n";
        }
    }

    void encode(std::string str){
        std::string temp;
        for(char i = 0; str[i] != '\0'; i++){
            for (const auto &pair: codes) {
                if(pair.first == str[i]){
                    temp.append(pair.second);
                }
            }
        }

        std::cout<<temp<<"\n";

    } 
    void decode(const std::string &str) {
        std::shared_ptr<HuffmanNode> current = root;

        for (char c : str) {
            if (!current) break;  

            
            if (c == '0') {
                current = current->left;
            } else if (c == '1') {
                current = current->right;
            } else {
                continue; 
            }

            
            if (current->isLeaf()) {
                std::cout << current->data;
                current = root;
            }
        }
    }

};


int main() {

    std::vector<char> characters = {'a', 'b', 'c', 'd', 'e', 'f'};
    std::vector<unsigned> frequencies = {5, 9, 12, 13, 16, 45};

    HuffmanCoder coder;
    coder.buildTree(characters, frequencies);
    coder.printCodes();
    

    coder.encode("fedab");
    coder.decode("011110111001101");


    return 0;
}