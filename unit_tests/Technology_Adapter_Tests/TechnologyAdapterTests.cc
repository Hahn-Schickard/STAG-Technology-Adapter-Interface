#include "TechnologyAdapter.hpp"

#include <Information_Model_Mocks/MockBuilder.hpp>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

namespace Technology_Adapter::testing {
using namespace std;
using namespace ::testing;
using namespace Information_Model;
using namespace Information_Model::testing;

struct TechnologyAdapterMock : public TechnologyAdapter {
  TechnologyAdapterMock() : TechnologyAdapter("MockTechnologyAdapter") {
    ON_CALL(*this, start).WillByDefault([this]() {
      TechnologyAdapter::start();
    });
    ON_CALL(*this, stop).WillByDefault([this]() { TechnologyAdapter::stop(); });
  }

  ~TechnologyAdapterMock() override = default;

  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, stop, (), (override));
  MOCK_METHOD(void, interfaceSet, (), (override));
};

struct TechnologyAdapterTests : public ::testing::Test {
  void SetUp() override { tested = make_shared<TechnologyAdapterMock>(); }

  void TearDown() override { tested.reset(); }

  shared_ptr<TechnologyAdapterMock> tested;
};

TEST_F(TechnologyAdapterTests, setInterfacesThrowsInvalidArg) {
  EXPECT_CALL(*tested, interfaceSet()).Times(Exactly(0));

  EXPECT_THAT([this]() { tested->setInterfaces(nullptr, nullptr); },
      ThrowsMessage<invalid_argument>(
          HasSubstr("Device Builder Factory can not be empty")));

  EXPECT_THAT(
      [this]() { tested->setInterfaces(nullptr, makeDummyModelRepo()); },
      ThrowsMessage<invalid_argument>(
          HasSubstr("Device Builder Factory can not be empty")));

  EXPECT_THAT(
      [this]() {
        tested->setInterfaces(
            []() { return unique_ptr<DeviceBuilder>(); }, nullptr);
      },
      ThrowsMessage<invalid_argument>(HasSubstr("Model Repository can not be "
                                                "empty")));
}

TEST_F(TechnologyAdapterTests, canStart) {
  EXPECT_CALL(*tested, interfaceSet()).Times(Exactly(1));

  tested->setInterfaces(
      []() { return unique_ptr<DeviceBuilder>(); }, makeDummyModelRepo());

  EXPECT_CALL(*tested, start()).Times(Exactly(1));

  EXPECT_NO_THROW(tested->start());
}

TEST_F(TechnologyAdapterTests, canStop) {
  EXPECT_CALL(*tested, stop()).Times(Exactly(1));

  EXPECT_NO_THROW(tested->stop());
}

TEST_F(TechnologyAdapterTests, throwsDeviceBuilderFactoryNotSet) {
  EXPECT_CALL(*tested, start()).Times(Exactly(1));

  EXPECT_THROW(tested->getBuilder(), DeviceBuilderFactoryNotSet);
  EXPECT_THROW(tested->start(), DeviceBuilderFactoryNotSet);
}

TEST_F(TechnologyAdapterTests, throwsModelRepositoryNotSet) {
  EXPECT_THROW(tested->getRegistry(), ModelRepositoryNotSet);
}

TEST_F(TechnologyAdapterTests, returnsName) {
  EXPECT_EQ(tested->name(), "MockTechnologyAdapter");
}

TEST_F(TechnologyAdapterTests, canUseRegistry) {
  EXPECT_CALL(*tested, interfaceSet()).Times(Exactly(1));

  MockFunction<bool(const DevicePtr&)> adder_mock;
  MockFunction<bool(const string&)> remover_mock;
  tested->setInterfaces([]() { return unique_ptr<DeviceBuilder>(); },
      makeDummyModelRepo(
          adder_mock.AsStdFunction(), remover_mock.AsStdFunction()));

  auto mock_builder = make_unique<MockBuilder>();
  mock_builder->setDeviceInfo("mock_device_id",
      BuildInfo{"mock_device_name", "mock device description"});
  mock_builder->addReadable(
      BuildInfo{"readable_mock", "readable mock description"},
      DataType::Boolean);
  DevicePtr device_mock = mock_builder->result();
  mock_builder.reset();

  EXPECT_CALL(remover_mock, Call(_)).Times(Exactly(0));
  EXPECT_CALL(adder_mock, Call(_)).Times(Exactly(0));
  EXPECT_CALL(adder_mock, Call(device_mock))
      .Times(Exactly(1))
      .WillOnce(Return(true));
  EXPECT_CALL(remover_mock, Call(device_mock->id()))
      .Times(Exactly(1))
      .WillOnce(Return(true));

  auto registry = tested->getRegistry();
  EXPECT_NO_THROW(registry->registrate(device_mock));
  EXPECT_NO_THROW(registry->deregistrate(device_mock->id()));

  EXPECT_EQ(registry->size(), 0);
}

} // namespace Technology_Adapter::testing