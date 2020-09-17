#include "TechnologyAdapter_MOCK.hpp"
#include "TechnologyManagerInterface_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;
using namespace Information_Access_Manager::testing;

// TEST(TechnologyManagerInterfaceTest, canRegister) {
//   TechnologyManagerInterfaceMock manager;
//   EXPECT_CALL(manager, registerTechnologyAdapter(::testing::_));

//   manager.registerTechnologyAdapter(
//       make_shared<TechnologyAdapterMock>("I am not adapted!"));
// }

// TEST(TechnologyManagerInterfaceTest, canDeregister) {
//   TechnologyManagerInterfaceMock manager;
//   EXPECT_CALL(manager, deregisterTechnologyAdapter(::testing::_));

//   manager.deregisterTechnologyAdapter(
//       make_shared<TechnologyAdapterMock>("I may be adapted!"));
// }