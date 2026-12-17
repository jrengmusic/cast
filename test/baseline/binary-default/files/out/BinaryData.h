#pragma once

namespace BinaryData
{
    extern const char* first_bin;
    const int first_binSize = 3;

    extern const char* second_bin;
    const int second_binSize = 3;

    const int namedResourceListSize = 2;
    extern const char* namedResourceList[];
    extern const char* originalFilenames[];
    const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes);
    const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
}
