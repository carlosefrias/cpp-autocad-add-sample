#include "Circle3PCommand.h"

#include <windows.h>
#include <tchar.h>

#include <arxEntryPoint.h>

class CAutoCadAddonApp : public AcRxArxApp
{
public:
    CAutoCadAddonApp() : AcRxArxApp() {}

    virtual void RegisterServerComponents() override {}

    static void AutoCadAddonCIRCLE3P()
    {
        CreateCircleThrough3Points();
    }
};

IMPLEMENT_ARX_ENTRYPOINT(CAutoCadAddonApp)

ACED_ARXCOMMAND_ENTRY_AUTO(CAutoCadAddonApp, AutoCadAddon, CIRCLE3P, CIRCLE3P, ACRX_CMD_MODAL, nullptr)
