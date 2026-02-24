#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cstdint>

struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

class Serializer {
public:
    static void ensureInputFileExists(const std::string& filename);
    static ListNode* loadFromText(const std::string& filename);
    static void serializeBinary(ListNode* head, const std::string& filename);
    static ListNode* deserializeBinary(const std::string& filename);
    static void cleanList(ListNode* head);
};