#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

// Node structure for the Huffman Tree
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }

    Node(int frequency, Node* l, Node* r) {
        ch = '\0';
        freq = frequency;
        left = l;
        right = r;
    }
};

// Comparator for priority queue
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Build Huffman Tree from message
Node* buildHuffmanTree(const string& text) {
    unordered_map<char, int> freqMap;
    for (char c : text) {
        freqMap[c]++;
    }

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto pair : freqMap) {
        pq.push(new Node(pair.first, pair.second));
    }

    // Edge case: single distinct character
    if (pq.size() == 1) {
        Node* onlyNode = pq.top();
        pq.pop();
        Node* root = new Node(onlyNode->freq, onlyNode, nullptr);
        return root;
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* merged = new Node(left->freq + right->freq, left, right);
        pq.push(merged);
    }

    return pq.top();
}

// Generate Huffman codes by traversing the tree
void generateCodes(Node* root, const string& code, unordered_map<char, string>& huffmanCodes) {
    if (!root) return;

    if (!root->left && !root->right) {
        huffmanCodes[root->ch] = code.empty() ? "0" : code;
    }

    generateCodes(root->left, code + "0", huffmanCodes);
    generateCodes(root->right, code + "1", huffmanCodes);
}

// Display tree structure / character code table
void displayHuffmanTree(Node* root, const string& code = "") {
    if (!root) return;

    if (!root->left && !root->right) {
        string displayCode = code.empty() ? "0" : code;
        if (root->ch == ' ') {
            cout << "  '[SPACE]' : " << displayCode << "\n";
        } else {
            cout << "  '" << root->ch << "'       : " << displayCode << "\n";
        }
        return;
    }

    displayHuffmanTree(root->left, code + "0");
    displayHuffmanTree(root->right, code + "1");
}

// Decode the encoded binary bitstream using the Huffman Tree
string decodeMessage(Node* root, const string& encodedStr) {
    string decodedStr = "";
    Node* curr = root;

    // Single distinct character handling
    if (!root->left && !root->right) {
        for (size_t i = 0; i < encodedStr.size(); i++) {
            decodedStr += root->ch;
        }
        return decodedStr;
    }

    for (char bit : encodedStr) {
        if (bit == '0') curr = curr->left;
        else curr = curr->right;

        if (!curr->left && !curr->right) {
            decodedStr += curr->ch;
            curr = root;
        }
    }
    return decodedStr;
}

// Memory cleanup
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Login interface
bool loginSystem() {
    const string correctUser = "admin";
    const string correctPass = "passw0rd";

    string username, password;
    cout << "========================================\n";
    cout << "             LOGIN SYSTEM               \n";
    cout << "========================================\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    cin.ignore(); // consume remaining newline

    if (username == correctUser && password == correctPass) {
        cout << "\n[+] Authentication successful! Access granted.\n\n";
        return true;
    } else {
        cout << "\n[-] Invalid username or password! Access denied.\n";
        return false;
    }
}

int main() {
    if (!loginSystem()) {
        return 1;
    }

    // --- SENDER END ---
    cout << "========================================\n";
    cout << "              SENDER END                \n";
    cout << "========================================\n";
    cout << "Enter the secret message: ";
    string message;
    getline(cin, message);

    if (message.empty()) {
        cout << "Error: Cannot encode an empty message.\n";
        return 0;
    }

    // Build tree & generate codes
    Node* huffmanTreeRoot = buildHuffmanTree(message);
    unordered_map<char, string> huffmanCodes;
    generateCodes(huffmanTreeRoot, "", huffmanCodes);

    // Encode message
    string encodedMessage = "";
    for (char c : message) {
        encodedMessage += huffmanCodes[c];
    }

    cout << "\n[+] Message successfully encoded & compressed.\n";
    cout << "[+] Huffman Tree and Encoded Payload sent to Receiver.\n\n";

    // --- RECEIVER END ---
    cout << "========================================\n";
    cout << "             RECEIVER END               \n";
    cout << "========================================\n";
    cout << "Received Encrypted/Encoded Bitstream:\n" << encodedMessage << "\n\n";

    cout << "Received Huffman Tree Code Mappings:\n";
    displayHuffmanTree(huffmanTreeRoot);
    cout << "\n";

    // Recover message
    string originalMessage = decodeMessage(huffmanTreeRoot, encodedMessage);
    cout << "Recovered Original Message: " << originalMessage << "\n";
    cout << "========================================\n";

    freeTree(huffmanTreeRoot);
    return 0;
}