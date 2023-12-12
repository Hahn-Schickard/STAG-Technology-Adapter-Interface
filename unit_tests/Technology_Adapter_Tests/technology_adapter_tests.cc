#include "Information_Model/mocks/DeviceBuilderInterface_MOCK.hpp"
#include "Information_Model/mocks/DeviceMockBuilder.hpp"
#include "ModelRepositoryInterface_MOCK.hpp"
#include "TechnologyAdapter_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Information_Model;
using namespace Information_Model::testing;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;

struct TechnologyAdapterInterfaceTest : public ::testing::Test {
protected:
  void SetUp() override { adapter_ = std::make_shared<TAI_Mock>("adopt me!"); }

  static auto makeMockFactory() {
    return []() { return std::make_unique<DeviceMockBuilder>(); };
  }

  static auto makeFactoryMock() {
    return []() { return std::make_unique<DeviceBuilderMock>(); };
  }

  static auto makeRegistry() {
    return NonemptyPointer::make_shared<ModelRepositoryMock>();
  }

  TAI_MockPtr adapter_;
};

// NOLINTNEXTLINE
TEST_F(TechnologyAdapterInterfaceTest, canSetBuildingAndRegistrationInterface) {
  EXPECT_CALL(*adapter_, interfaceSet());

  adapter_->setInterfaces(makeFactoryMock(), makeRegistry());
}

// NOLINTNEXTLINE
TEST_F(TechnologyAdapterInterfaceTest, canStart) {
  adapter_->setInterfaces(makeFactoryMock(), makeRegistry());

  EXPECT_CALL(*adapter_, start());

  EXPECT_NO_THROW(adapter_->start());
}

// NOLINTNEXTLINE
TEST_F(TechnologyAdapterInterfaceTest, canRegisterDevice) {
  auto registry = makeRegistry();
  adapter_->setInterfaces(makeMockFactory(), registry);

  EXPECT_CALL(*registry, add(::testing::_));

  auto model_builder = adapter_->getDeviceBuilder();
  model_builder->buildDeviceBase("12345", "Mock Device", "Just a mock");
  auto id = model_builder->addReadableMetric("Mock read",
      "Just a mocked read functionality", DataType::BOOLEAN, nullptr);
  DevicePtr device = model_builder->getResult();

  auto model_registry = adapter_->getDeviceRegistry();
  EXPECT_NO_THROW(model_registry->registrate(NonemptyDevicePtr(device)));
}

// NOLINTNEXTLINE
TEST_F(TechnologyAdapterInterfaceTest, canDeregisterDevice) {
  auto registry = makeRegistry();
  adapter_->setInterfaces(makeFactoryMock(), registry);

  EXPECT_CALL(*registry, remove(::testing::_));

  auto model_registry = adapter_->getDeviceRegistry();

  EXPECT_NO_THROW(model_registry->deregistrate("Imaginary_Device_ID"));
}

// NOLINTNEXTLINE
TEST_F(TechnologyAdapterInterfaceTest, throwsRuntimeErrorOnBadStart) {
  EXPECT_CALL(*adapter_, start());

  EXPECT_THROW(adapter_->start(), runtime_error);
}

// NOLINTNEXTLINE
TEST_F(TechnologyAdapterInterfaceTest, canStop) {
  EXPECT_CALL(*adapter_, stop());

  EXPECT_NO_THROW(adapter_->stop());
}
