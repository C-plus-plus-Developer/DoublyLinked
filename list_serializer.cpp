#include "list_serializer.h"

void Serializer::ensureInputFileExists(const std::string& filename) {
    std::ifstream checkFile(filename);
    if (checkFile.good()) return;
    checkFile.close();

    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        outFile << "apple;2\n" << "banana;-1\n" << "carrot;1\n";
        outFile.close();
    }
}

ListNode* Serializer::loadFromText(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) return nullptr;

    std::vector<ListNode*> nodes;
    std::vector<int> randIndices;
    std::string line;

    while (std::getline(inFile, line)) {
        size_t delimiterPos = line.find(';');
        if (delimiterPos == std::string::npos) continue;

        std::string dataPart = line.substr(0, delimiterPos);
        std::string indexPart = line.substr(delimiterPos + 1);

        int randIdx = -1;
        try { randIdx = std::stoi(indexPart); } catch (...) {}

        ListNode* newNode = new ListNode{nullptr, nullptr, nullptr, dataPart};
        nodes.push_back(newNode);
        randIndices.push_back(randIdx);
    }

    inFile.close();
    if (nodes.empty()) return nullptr;

    for (size_t i = 0; i < nodes.size(); ++i) {
        if (i < nodes.size() - 1) {
            nodes[i]->next = nodes[i + 1];
            nodes[i + 1]->prev = nodes[i];
        }
        int rIdx = randIndices[i];
        nodes[i]->rand = (rIdx >= 0 && rIdx < static_cast<int>(nodes.size())) ? nodes[rIdx] : nullptr;
    }
    return nodes[0];
}

void Serializer::serializeBinary(ListNode* head, const std::string& filename) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile.is_open()) return;

    std::unordered_map<ListNode*, int> nodeToIndex;
    int index = 0;
    ListNode* curr = head;
    while (curr) {
        nodeToIndex[curr] = index++;
        curr = curr->next;
    }

    uint64_t count = index;
    outFile.write(reinterpret_cast<const char*>(&count), sizeof(count));

    curr = head;
    while (curr) {
        uint64_t dataLen = curr->data.size();
        outFile.write(reinterpret_cast<const char*>(&dataLen), sizeof(dataLen));
        if (dataLen > 0) outFile.write(curr->data.c_str(), dataLen);

        int64_t randIdx = (curr->rand && nodeToIndex.contains(curr->rand)) ? nodeToIndex[curr->rand] : -1;
        outFile.write(reinterpret_cast<const char*>(&randIdx), sizeof(randIdx));
        curr = curr->next;
    }
}

ListNode* Serializer::deserializeBinary(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile.is_open()) return nullptr;

    uint64_t count = 0;
    inFile.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (count == 0) return nullptr;

    std::vector<ListNode*> nodes(count);
    std::vector<int64_t> randIndices(count);

    for (uint64_t i = 0; i < count; ++i) {
        nodes[i] = new ListNode();

        uint64_t dataLen = 0;
        inFile.read(reinterpret_cast<char*>(&dataLen), sizeof(dataLen));

        if (dataLen > 0) {
            std::string data(dataLen, '\0');
            inFile.read(data.data(), dataLen);
            nodes[i]->data = std::move(data);
        }

        int64_t randIdx = -1;
        inFile.read(reinterpret_cast<char*>(&randIdx), sizeof(randIdx));
        randIndices[i] = randIdx;
    }

    for (uint64_t i = 0; i < count; ++i) {
        if (i < count - 1) {
            nodes[i]->next = nodes[i + 1];
            nodes[i + 1]->prev = nodes[i];
        }
        if (randIndices[i] >= 0 && randIndices[i] < static_cast<int64_t>(count))
            nodes[i]->rand = nodes[randIndices[i]];
    }
    return nodes[0];
}

void Serializer::cleanList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}