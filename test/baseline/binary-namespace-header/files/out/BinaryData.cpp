#include "TestData.h"
#include <cstring>

namespace TestData
{
static const unsigned char resourceData0[] = {
    0x61, 0x62, 0x63, 0x00,
};
const char* first_bin = reinterpret_cast<const char*> (resourceData0);

const char* namedResourceList[] = { "first_bin" };
const char* originalFilenames[] = { "first.bin" };
static const char* const resourcePointers[] = { first_bin };
static const int resourceSizes[] = { 3 };
const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes)
{
    for (int index { 0 }; index < namedResourceListSize; ++index)
        if (std::strcmp (namedResourceList[index], resourceNameUTF8) == 0)
        {
            dataSizeInBytes = resourceSizes[index];
            return resourcePointers[index];
        }

    dataSizeInBytes = 0;
    return nullptr;
}

const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8)
{
    for (int index { 0 }; index < namedResourceListSize; ++index)
        if (std::strcmp (namedResourceList[index], resourceNameUTF8) == 0)
            return originalFilenames[index];

    return nullptr;
}
}
