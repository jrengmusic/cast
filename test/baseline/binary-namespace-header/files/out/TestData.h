#pragma once

namespace TestData
{
    extern const char* first_bin;
    const int first_binSize = 3;

    const int namedResourceListSize = 1;
    extern const char* namedResourceList[];
    extern const char* originalFilenames[];
    const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes);
    const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
}
