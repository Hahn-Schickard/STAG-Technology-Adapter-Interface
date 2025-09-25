
#include "ModelRepository.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <functional>
#include <memory>

namespace Technology_Adapter::testing {
using namespace std;
using namespace ::testing;
using namespace Information_Model;

struct ModelRepositoryTests : public Test {
  void SetUp() override {
    tested = makeDummyModelRepo(
        adder_mock.AsStdFunction(), remover_mock.AsStdFunction());
  }

  void TearDown() override { tested.reset(); }

  MockFunction<bool(const DevicePtr&)> adder_mock;
  MockFunction<bool(const string&)> remover_mock;
  ModelRepositoryPtr tested;
};

TEST_F(ModelRepositoryTests, canAdd) {
  EXPECT_CALL(remover_mock, Call(_)).Times(Exactly(0));
  EXPECT_CALL(adder_mock, Call(_)).Times(Exactly(0));
  EXPECT_CALL(adder_mock, Call(DevicePtr{}))
      .Times(Exactly(1))
      .WillOnce(Return(true));

  EXPECT_TRUE(tested->add(DevicePtr{}));
}

TEST_F(ModelRepositoryTests, canRemove) {
  EXPECT_CALL(remover_mock, Call(_)).Times(Exactly(0));
  EXPECT_CALL(adder_mock, Call(_)).Times(Exactly(0));
  EXPECT_CALL(remover_mock, Call("test_id"))
      .Times(Exactly(1))
      .WillOnce(Return(true));

  EXPECT_TRUE(tested->remove("test_id"));
}
} // namespace Technology_Adapter::testing