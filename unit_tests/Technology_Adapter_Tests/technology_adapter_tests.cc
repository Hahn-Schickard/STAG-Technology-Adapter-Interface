#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"
#include "Information_Model/mocks/DeviceMockBuilder.hpp"
#include "ModelRepositoryInterface_MOCK.hpp"
#include "TechnologyAdapter_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Information_Model;
using namespace Information_Model::testing;
using namespace Technology_Adapter::testing;

// NOLINTNEXTLINE
TEST(TechnologyAdapterInterfaceTest, canSetBuildingAndRegistrationInterface) {
  TAI_Mock adapter("adopt me!");
  EXPECT_CALL(adapter, interfaceSet());

  adapter.setInterfaces(NonemptyPointer::make_shared<DeviceBuilderMock>(),
      NonemptyPointer::make_shared<ModelRepositoryMock>());
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterInterfaceTest, canStart) {
  TAI_Mock adapter("adopt me!");
  adapter.setInterfaces(NonemptyPointer::make_shared<DeviceBuilderMock>(),
      NonemptyPointer::make_shared<ModelRepositoryMock>());

  EXPECT_CALL(adapter, start());

  EXPECT_NO_THROW(adapter.start());
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterInterfaceTest, canRegisterDevice) {
  TAI_Mock adapter("adopt me!");
  auto builder = NonemptyPointer::make_shared<DeviceMockBuilder>();
  auto registry = NonemptyPointer::make_shared<ModelRepositoryMock>();
  adapter.setInterfaces(builder, registry);

  EXPECT_CALL(*(registry.get()), add(::testing::_));

  auto model_builder = adapter.getDeviceBuilder();
  model_builder->buildDeviceBase("12345", "Mock Device", "Just a mock");
  model_builder->addReadableMetric("Mock read",
      "Just a mocked read functionality", DataType::BOOLEAN, nullptr);
  DevicePtr device = model_builder->getResult();

  auto model_registry = adapter.getDeviceRegistry();
  EXPECT_NO_THROW(model_registry->registerDevice(NonemptyDevicePtr(device)));
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterInterfaceTest, canDeregisterDevice) {
  TAI_Mock adapter("adopt me!");
  auto builder = NonemptyPointer::make_shared<DeviceBuilderMock>();
  auto registry = NonemptyPointer::make_shared<ModelRepositoryMock>();
  adapter.setInterfaces(builder, registry);

  EXPECT_CALL(*(registry.get()), remove(::testing::_));

  auto model_registry = adapter.getDeviceRegistry();

  EXPECT_NO_THROW(model_registry->deregisterDevice("Imaginary_Device_ID"));
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterInterfaceTest, throwsRuntimeErrorOnBadStart) {
  TAI_Mock adapter("adopt me!");

  EXPECT_CALL(adapter, start());

  EXPECT_THROW(adapter.start(), runtime_error);
}

// NOLINTNEXTLINE
TEST(TechnologyAdapterInterfaceTest, canStop) {
  TAI_Mock adapter("adopt me!");

  EXPECT_CALL(adapter, stop());

  EXPECT_NO_THROW(adapter.stop());
}
