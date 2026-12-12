#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_MSG_LEN 1024

// Huffman Tree Node
typedef struct Node {
    char ch;
    int freq;
    struct Node *left, *right;
} Node;

// Min-Heap structure for Huffman Tree construction
typedef struct MinHeap {
    int size;
    int capacity;
    Node** array;
} MinHeap;

// Create a new Huffman tree node
Node* createNode(char ch, int freq) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

// Create a min-heap
MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (Node**)malloc(minHeap->capacity * sizeof(Node*));
    return minHeap;
}

void swapNode(Node** a, Node** b) {
    Node* temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

Node* extractMin(MinHeap* minHeap) {
    Node* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap* minHeap, Node* node) {
    ++minHeap->size;
    int i = minHeap->size - 1;
    while (i && node->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;
}

// Build Huffman Tree
Node* buildHuffmanTree(char* text, int len) {
    int freq[256] = {0};
    for (int i = 0; i < len; i++) {
        freq[(unsigned char)text[i]]++;
    }

    MinHeap* minHeap = createMinHeap(MAX_TREE_NODES);

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            insertMinHeap(minHeap, createNode((char)i, freq[i]));
        }
    }

    if (minHeap->size == 1) {
        Node* single = extractMin(minHeap);
        Node* parent = createNode('\0', single->freq);
        parent->left = single;
        free(minHeap->array);
        free(minHeap);
        return parent;
    }

    while (minHeap->size > 1) {
        Node* left = extractMin(minHeap);
        Node* right = extractMin(minHeap);

        Node* top = createNode('\0', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }

    Node* root = extractMin(minHeap);
    free(minHeap->array);
    free(minHeap);
    return root;
}

// Generate Huffman lookup table
void storeCodes(Node* root, int arr[], int top, char codes[256][256]) {
    if (root->left) {
        arr[top] = 0;
        storeCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        storeCodes(root->right, arr, top + 1, codes);
    }
    if (!root->left && !root->right) {
        int idx = 0;
        for (int i = 0; i < top; i++) {
            codes[(unsigned char)root->ch][idx++] = arr[i] + '0';
        }
        if (top == 0) codes[(unsigned char)root->ch][idx++] = '0';
        codes[(unsigned char)root->ch][idx] = '\0';
    }
}

// Display tree character mappings
void displayHuffmanTree(Node* root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        displayHuffmanTree(root->left, arr, top + 1);
    }
    if (root->right) {
        arr[top] = 1;
        displayHuffmanTree(root->right, arr, top + 1);
    }
    if (!root->left && !root->right) {
        if (root->ch == ' ') printf("  '[SPACE]' : ");
        else printf("  '%c'       : ", root->ch);

        if (top == 0) {
            printf("0\n");
        } else {
            for (int i = 0; i < top; i++) printf("%d", arr[i]);
            printf("\n");
        }
    }
}

// Decode compressed string
void decodeMessage(Node* root, const char* encodedStr, char* decodedStr) {
    int idx = 0;
    Node* curr = root;

    if (!root->left && !root->right) {
        int len = strlen(encodedStr);
        for (int i = 0; i < len; i++) decodedStr[idx++] = root->ch;
        decodedStr[idx] = '\0';
        return;
    }

    for (int i = 0; encodedStr[i] != '\0'; i++) {
        if (encodedStr[i] == '0') curr = curr->left;
        else curr = curr->right;

        if (!curr->left && !curr->right) {
            decodedStr[idx++] = curr->ch;
            curr = root;
        }
    }
    decodedStr[idx] = '\0';
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

// Login verification
int loginSystem() {
    char username[50], password[50];
    const char validUser[] = "admin";
    const char validPass[] = "pass123";

    printf("========================================\n");
    printf("             LOGIN SYSTEM               \n");
    printf("========================================\n");
    printf("Username: ");
    if (scanf("%49s", username) != 1) return 0;
    printf("Password: ");
    if (scanf("%49s", password) != 1) return 0;
    while (getchar() != '\n'); // clear newline

    if (strcmp(username, validUser) == 0 && strcmp(password, validPass) == 0) {
        printf("\n[+] Authentication successful! Access granted.\n\n");
        return 1;
    } else {
        printf("\n[-] Invalid credentials! Access denied.\n");
        return 0;
    }
}

int main() {
    if (!loginSystem()) {
        return 1;
    }

    // --- SENDER END ---
    printf("========================================\n");
    printf("              SENDER END                \n");
    printf("========================================\n");
    printf("Enter the secret message: ");
    char message[MAX_MSG_LEN];
    if (!fgets(message, sizeof(message), stdin)) return 0;

    // Strip trailing newline
    message[strcspn(message, "\r\n")] = 0;
    int len = strlen(message);
    if (len == 0) {
        printf("Error: Message is empty.\n");
        return 0;
    }

    Node* root = buildHuffmanTree(message, len);

    char codes[256][256] = {{0}};
    int arr[256];
    storeCodes(root, arr, 0, codes);

    char encodedMessage[MAX_MSG_LEN * 8] = "";
    for (int i = 0; i < len; i++) {
        strcat(encodedMessage, codes[(unsigned char)message[i]]);
    }

    printf("\n[+] Message compressed and hidden.\n");
    printf("[+] Transmitting Encrypted message and Huffman Tree...\n\n");

    // --- RECEIVER END ---
    printf("========================================\n");
    printf("             RECEIVER END               \n");
    printf("========================================\n");
    printf("Received Encrypted/Encoded Bitstream:\n%s\n\n", encodedMessage);

    printf("Received Huffman Tree Code Mappings:\n");
    displayHuffmanTree(root, arr, 0);
    printf("\n");

    char decodedMessage[MAX_MSG_LEN];
    decodeMessage(root, encodedMessage, decodedMessage);
    printf("Recovered Original Message: %s\n", decodedMessage);
    printf("========================================\n");

    freeTree(root);
    return 0;
}