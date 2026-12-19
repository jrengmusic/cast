#include <jam.h>
#include "../Source/BinaryDataWriter.h"

int main (int argc, char* argv[])
{
    const auto result { BinaryDataWriter::toDirectory (jam::ArgumentList { argc, argv }) };

    if (result.wasOk())
        return 0;

    fprintf (stderr, "%s\n", result.getErrorMessage().c_str());
    return 1;
}
