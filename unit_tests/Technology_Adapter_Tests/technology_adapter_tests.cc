#include "BuildingAndRegistrationInterface_MOCK.hpp"
#include "TechnologyAdapter_MOCK.hpp"

#include <gtest/gtest.h>
#include <memory>

using namespace std;
using namespace Technology_Adapter::testing;
using namespace Information_Access_Manager::testing;

TEST(TechnologyAdapterTest, canSetBuildingAndRegistrationInterface) {
  TechnologyAdapterMock adapter("adopt me!");
  EXPECT_CALL(adapter, interfaceSet());

  EXPECT_TRUE(
      adapter.setBuildingAndRegistrationInterface(make_shared<MockBnR>()));
}

TEST(TechnologyAdapterTest,
     returnFalseForBadSetBuildingAndRegistrationInterface) {
  TechnologyAdapterMock adapter("so lonly...");
  EXPECT_TRUE(
      adapter.setBuildingAndRegistrationInterface(make_shared<MockBnR>()));
  EXPECT_FALSE(
      adapter.setBuildingAndRegistrationInterface(shared_ptr<MockBnR>()));
}

TEST(TechnologyAdapterTest, canStart) {
  TechnologyAdapterMock adapter("adopt me!");
  adapter.setBuildingAndRegistrationInterface(make_shared<MockBnR>());

  EXPECT_CALL(adapter, start());

  EXPECT_NO_THROW(adapter.start());
}

TEST(TechnologyAdapterTest, throwsRuntimeErrorOnBadStart) {
  TechnologyAdapterMock adapter("adopt me!");

  EXPECT_CALL(adapter, start());

  EXPECT_THROW(adapter.start(), runtime_error);
}

TEST(TechnologyAdapterTest, canStop) {
  TechnologyAdapterMock adapter("adopt me!");

  EXPECT_CALL(adapter, stop());

  EXPECT_NO_THROW(adapter.stop());
}