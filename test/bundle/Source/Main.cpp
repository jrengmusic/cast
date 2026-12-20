#include <jam.h>
#include "generated/ProjectInfo.h"

class BundleCanaryApplication final : public jam::ApplicationBase
{
public:
    const jam::String getApplicationName() override
    {
        return jam::String { ProjectInfo::projectName };
    }

    const jam::String getApplicationVersion() override
    {
        return jam::String { ProjectInfo::versionString };
    }

    void initialise (const jam::String&) override
    {
        quit();
    }

    void shutdown() override
    {
    }
};

START_JAM_APPLICATION (BundleCanaryApplication)
