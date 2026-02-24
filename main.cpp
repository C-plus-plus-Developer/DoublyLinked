#include "list_serializer.h"

int main() {
    std::string inputFile = "inlet.in";
    std::string outputFile = "outlet.out";

    Serializer::ensureInputFileExists(inputFile);
    ListNode* head = Serializer::loadFromText(inputFile);
    if (!head) return 1;

    Serializer::serializeBinary(head, outputFile);
    ListNode* restored = Serializer::deserializeBinary(outputFile);
    if (restored) Serializer::cleanList(restored);

    Serializer::cleanList(head);
    return 0;
}