#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"
#include "ModelRegistryInterface_MOCK.hpp"
#include "TechnologyAdapter_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Information_Model::testing;
using namespace Technology_Adapter::testing;

// NOLINTNEXTLINE
TEST(TechnologyAdapterTest, canSetBuildingAndRegistrationInterface) {
  TechnologyAdapterMock adapter("adopt me!");
  EXPECT_CALL(adapter, interfaceSet());

  adapter.setInterfaces(make_shared<DeviceBuilderInterfaceMock>(),
      make_shared<ModelRegistryMock>());
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterTest, canStart) {
  TechnologyAdapterMock adapter("adopt me!");
  adapter.setInterfaces(make_shared<DeviceBuilderInterfaceMock>(),
      make_shared<ModelRegistryMock>());

  EXPECT_CALL(adapter, start());

  EXPECT_NO_THROW(adapter.start());
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterTest, throwsRuntimeErrorOnBadStart) {
  TechnologyAdapterMock adapter("adopt me!");

  EXPECT_CALL(adapter, start());

  EXPECT_THROW(adapter.start(), runtime_error);
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterTest, canStop) {
  TechnologyAdapterMock adapter("adopt me!");

  EXPECT_CALL(adapter, stop());

  EXPECT_NO_THROW(adapter.stop());
}
