#include "TechnologyAdapter_MOCK.hpp"
#include "TechnologyManagerInterface_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;

// NOLINTNEXTLINE
TEST(TechnologyManagerInterfaceTest,
    callingBaseImplementationThrowsRuntimeError) {
  auto technology_manager = TechnologyManagerInterface();

  EXPECT_THROW(technology_manager.registerTechnologyAdapter({}), runtime_error);
  EXPECT_THROW(
      technology_manager.deregisterTechnologyAdapter({}), runtime_error);
}

// NOLINTNEXTLINE
TEST(TechnologyManagerInterfaceTest, canRegister) {
  TechnologyManagerInterfaceMock manager;
  EXPECT_CALL(manager, registerTechnologyAdapter(::testing::_));

  manager.registerTechnologyAdapter(make_shared<TAI_Mock>("I am not adapted!"));
}

// NOLINTNEXTLINE
TEST(TechnologyManagerInterfaceTest, canDeregister) {
  TechnologyManagerInterfaceMock manager;
  EXPECT_CALL(manager, deregisterTechnologyAdapter(::testing::_));

  manager.deregisterTechnologyAdapter(
      make_shared<TAI_Mock>("I may be adapted!"));
}
