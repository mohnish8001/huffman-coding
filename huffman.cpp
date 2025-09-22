#include <iostream>
#include <queue>
#include <unordered_map>
#include <string>
using namespace std;
// Node structure for Huffman tree
struct Node {
char ch;
int freq;
Node* left;
Node* right;
Node(char ch, int freq) : ch(ch), freq(freq), left(nullptr), right(nullptr) {}
};
// Compare for priority queue
struct Compare {
bool operator()(Node* l, Node* r) {
return l->freq > r->freq;
}
};
// Generate Huffman codes
void generateCodes(Node* root, const string& str, unordered_map<char, string>& huffmanCode)
{
if (!root) return;
if (!root->left && !root->right) {
huffmanCode[root->ch] = str;
}
generateCodes(root->left, str + "0", huffmanCode);
generateCodes(root->right, str + "1", huffmanCode);
}
// Build Huffman tree
Node* buildHuffmanTree(const string& text) {
unordered_map<char, int> freq;
for (char ch : text) {
freq[ch]++;
}
priority_queue<Node*, vector<Node*>, Compare> pq;
for (auto& pair : freq) {
pq.push(new Node(pair.first, pair.second));
}
while (pq.size() > 1) {
Node* left = pq.top(); pq.pop();
Node* right = pq.top(); pq.pop();
Node* merged = new Node('\0', left->freq + right->freq);
merged->left = left;
merged->right = right;
pq.push(merged);
}
return pq.top();
}
// Encode the text
string encode(const string& text, unordered_map<char, string>& huffmanCode) {
string encoded = "";
for (char ch : text) {
encoded += huffmanCode[ch];
}
return encoded;
}
// Decode the text
string decode(Node* root, const string& encoded) {
string decoded = "";
Node* current = root;
for (char bit : encoded) {
if (bit == '0') current = current->left;
else current = current->right;
if (!current->left && !current->right) {
decoded += current->ch;
current = root;
}
}
return decoded;
}
int main() {
string text;
cout << "Enter text: ";
getline(cin, text);
if (text.empty()) {
cout << "Empty input!\n";
return 0;
}
Node* root = buildHuffmanTree(text);
unordered_map<char, string> huffmanCode;
generateCodes(root, "", huffmanCode);
cout << "\n=== Huffman Codes ===\n";
for (auto& pair : huffmanCode) {
if (pair.first == ' ') cout << "' ' : " << pair.second << endl;
else cout << pair.first << " : " << pair.second << endl;
}
string encodedText = encode(text, huffmanCode);
string decodedText = decode(root, encodedText);
int originalSize = text.size() * 8; // 8 bits per character
int compressedSize = encodedText.size(); // total bits after compression
cout << "\n=== Compression Report ===\n";
cout << "Original Size : " << originalSize << " bits (" << text.size() << " bytes)\n";
cout << "Compressed Size: " << compressedSize << " bits (" << compressedSize / 8.0 << "
bytes)\n";
cout << "Compression Ratio: " << ((double)compressedSize / originalSize) * 100 << "%\n";
cout << "\n=== Decoded Text ===\n";
cout << decodedText << endl;
return 0;
}
