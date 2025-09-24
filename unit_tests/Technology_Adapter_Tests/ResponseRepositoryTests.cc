#include "ResponseRepository.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

namespace Technology_Adapter::testing {
using namespace std;
using namespace ::testing;
using namespace Information_Model;

struct ResponseRepositoryTestParam {
  string name;
  PromisedResponsesPtr promises;

  // NOLINTNEXTLINE(readability-identifier-naming)
  friend void PrintTo(
      const ResponseRepositoryTestParam& param, std::ostream* os) {
    *os << "(test: " << param.name
        << ", response_repo_ptr:" << &(param.promises) << ")";
  }
};

struct ResponseRepositoryTests : TestWithParam<ResponseRepositoryTestParam> {
  void SetUp() override { tested = GetParam().promises; }

  void TearDown() override { tested.reset(); }

  PromisedResponsesPtr tested;
};

TEST_P(ResponseRepositoryTests, fulfillThrowsPromiseNotFound) {
  EXPECT_THROW(tested->fulfill(27, true), PromiseNotFound);

  auto future_result = tested->promise();

  EXPECT_EQ(future_result.id(), 0);

  EXPECT_NO_THROW(tested->fulfill(0, true));

  EXPECT_EQ(future_result.get(), DataVariant(true));

  EXPECT_THROW(tested->fulfill(0, true), PromiseNotFound);
}

TEST_P(ResponseRepositoryTests, canFulfillWithValue) {
  auto future_result = tested->promise();

  EXPECT_EQ(future_result.id(), 0);

  EXPECT_NO_THROW(tested->fulfill(0, true));

  EXPECT_EQ(future_result.get(), DataVariant(true));
}

TEST_P(ResponseRepositoryTests, canPromiseException) {
  auto future_result = tested->promise(
      make_exception_ptr(runtime_error("Auto reject exception")));

  EXPECT_EQ(future_result.id(), 0);

  EXPECT_THAT([&future_result]() { future_result.get(); },
      ThrowsMessage<runtime_error>(HasSubstr("Auto reject exception")));
}

TEST_P(ResponseRepositoryTests, canFulfillWithException) {
  auto future_result = tested->promise();

  EXPECT_EQ(future_result.id(), 0);

  EXPECT_NO_THROW(
      tested->fulfill(0, make_exception_ptr(runtime_error("Evil exception"))));

  EXPECT_THAT([&future_result]() { future_result.get(); },
      ThrowsMessage<runtime_error>(HasSubstr("Evil exception")));
}

TEST_P(ResponseRepositoryTests, canFulfillAll) {
  auto future_result_0 = tested->promise();
  auto future_result_1 = tested->promise();
  auto future_result_2 = tested->promise();

  EXPECT_EQ(tested->size(), 3);

  EXPECT_NO_THROW(tested->fulfillAll(
      make_exception_ptr(runtime_error("Fulfill all with an exception"))));

  EXPECT_THAT([&future_result_0]() { future_result_0.get(); },
      ThrowsMessage<runtime_error>(HasSubstr("Fulfill all with an exception")));

  EXPECT_THAT([&future_result_1]() { future_result_1.get(); },
      ThrowsMessage<runtime_error>(HasSubstr("Fulfill all with an exception")));

  EXPECT_THAT([&future_result_2]() { future_result_2.get(); },
      ThrowsMessage<runtime_error>(HasSubstr("Fulfill all with an exception")));

  EXPECT_EQ(tested->size(), 0);
}

INSTANTIATE_TEST_SUITE_P(ResponseRepositoryTestValues, ResponseRepositoryTests,
    testing::Values( // clang-format off
        ResponseRepositoryTestParam{
            "single_threaded",
            makeResponseRepository(false)
        },
        ResponseRepositoryTestParam{
            "multi_threaded", 
            makeResponseRepository(true)
        }
    ), // clang-format on
    [](const TestParamInfo<ResponseRepositoryTests::ParamType>& info) {
      return info.param.name;
    });
} // namespace Technology_Adapter::testing