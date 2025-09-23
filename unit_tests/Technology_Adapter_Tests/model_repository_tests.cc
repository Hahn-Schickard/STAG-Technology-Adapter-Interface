/*
#include "ModelRepositoryInterface_MOCK.hpp"
#include "TechnologyAdapterInterface.hpp"

#include "Information_Model/mocks/Device_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Information_Model;
using namespace Information_Model::testing;
using namespace Technology_Adapter;
using namespace Technology_Adapter::testing;

TEST(ModelRepositoryInterfaceTests,
    callingBaseImplementationThrowsRuntimeError) {
  auto model_repository = ModelRepositoryInterface();

  EXPECT_THROW(model_repository.add(NonemptyDevicePtr(
                   make_shared<MockDevice>("1234", "test", "test device"))),
      runtime_error);
  EXPECT_THROW(model_repository.remove("1234"), runtime_error);
}

class ModelRepositoryTests : public ::testing::Test {
protected:
  void SetUp() override {
    model_repository_mock_ = std::make_shared<ModelRepositoryMock>();
    device_registry_ = std::make_shared<DeviceRegistry>(
        NonemptyModelRepositoryInterfacePtr(model_repository_mock_));
  }

  ModelRepositoryMockPtr model_repository_mock_;
  DeviceRegistryPtr device_registry_;
};

TEST_F(ModelRepositoryTests, registrateCallsAdd) {
  auto device = NonemptyDevicePtr(
      std::make_shared<MockDevice>("1234", "test", "test device"));
  EXPECT_CALL(*model_repository_mock_, add(::testing::_))
      .Times(2)
      .WillOnce(::testing::Return(false))
      .WillOnce(::testing::Return(true));

  EXPECT_FALSE(device_registry_->registrate(device));
  EXPECT_TRUE(device_registry_->registrate(device));
}

TEST_F(ModelRepositoryTests, deregistrateCallsRemove) {
  string device_id = "1234";
  EXPECT_CALL(*model_repository_mock_, remove(device_id))
      .Times(3)
      .WillOnce(::testing::Return(true))
      .WillOnce(::testing::Return(true))
      .WillOnce(::testing::Return(false));

  EXPECT_FALSE(device_registry_->deregistrate(device_id));

  auto device = NonemptyDevicePtr(
      std::make_shared<MockDevice>("1234", "test", "test device"));
  EXPECT_CALL(*model_repository_mock_, add(::testing::_))
      .Times(1)
      .WillOnce(::testing::Return(true));
  EXPECT_TRUE(device_registry_->registrate(device));
  EXPECT_TRUE(device_registry_->deregistrate(device_id));

  EXPECT_FALSE(device_registry_->deregistrate(device_id));
} */