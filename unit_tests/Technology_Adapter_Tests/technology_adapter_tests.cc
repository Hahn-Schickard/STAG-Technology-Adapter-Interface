#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"
#include "Information_Model/mocks/DeviceMockBuilder.hpp"
#include "ModelRegistryInterface_MOCK.hpp"
#include "TechnologyAdapter_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Information_Model;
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
TEST(TechnologyAdapterTest, canRegisterDevice) {
  TechnologyAdapterMock adapter("adopt me!");
  auto builder = make_shared<DeviceMockBuilder>();
  auto registry = make_shared<ModelRegistryMock>();
  adapter.setInterfaces(builder, registry);

  EXPECT_CALL(*(registry.get()), registerDevice(::testing::_));

  auto model_builder = adapter.getDeviceBuilder();
  model_builder->buildDeviceBase("12345", "Mock Device", "Just a mock");
  model_builder->addReadableMetric("Mock read",
      "Just a mocked read functionality", DataType::BOOLEAN, nullptr);
  DevicePtr device = model_builder->getResult();

  auto model_registry = adapter.getModelRegistry();
  EXPECT_NO_THROW(model_registry->registerDevice(NonemptyDevicePtr(device)));
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterTest, canDeregisterDevice) {
  TechnologyAdapterMock adapter("adopt me!");
  auto builder = make_shared<DeviceBuilderInterfaceMock>();
  auto registry = make_shared<ModelRegistryMock>();
  adapter.setInterfaces(builder, registry);

  EXPECT_CALL(*(registry.get()), deregisterDevice(::testing::_));

  auto model_registry = adapter.getModelRegistry();

  EXPECT_NO_THROW(model_registry->deregisterDevice("Imaginary_Device_ID"));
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
