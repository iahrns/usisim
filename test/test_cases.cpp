//#undef UNIT_TESTS
#define UNIT_TESTS

#ifdef UNIT_TESTS

#include "testutilities.h"
#include "usisim.h"

#define COMPONENT_ID 8

using namespace USI;
using namespace Components;

CUSISim uut(COMPONENT_ID,"USIController");

RegisterFunctionsToUUT(CUSISim,uut,"database.db","USISim");

TEST(USIController, InitAndStart)
{
    EXPECT_TRUE(uut.StartUp() == TComponentResult::SUCCESS);
    EXPECT_TRUE(uut.ReadParameters() == TComponentResult::SUCCESS);
    EXPECT_TRUE(uut.FinishInit() == TComponentResult::SUCCESS);

    EXPECT_TRUE(uut.SaveTelemetryDescription("tm_description.txt") == TComponentResult::SUCCESS);
    EXPECT_TRUE(uut.SaveTelemetrySourceCode("tm_description.cpp") == TComponentResult::SUCCESS);

    TUInt psize = uut.GetTMPackageSize();
    uut.Log(INFOLVL,"Package size = %d",psize);
    uut.Log(INFOLVL,"Object size  = %d",sizeof(uut));

}

#endif //UNIT_TESTS


