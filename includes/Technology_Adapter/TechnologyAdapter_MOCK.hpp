#ifndef __TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP
#define __TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP

#include "TechnologyAdapter.hpp"

#include <gmock/gmock.h>

namespace Information_Access_Manager {
class TechnologyAdapterMock : public TechnologyAdapter {
  MOCK_METHOD(
      bool, setBuildingAndRegistrationInterface,
      (std::shared_ptr<
          Information_Model_Static_Part::BuildingAndRegistrationInterface>
           building_and_registration_interface),
      (override));

  MOCK_METHOD(bool, start, (), (override));
  MOCK_METHOD(bool, stop, (), (override));
};
} // namespace Information_Access_Manager

#endif //__TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP