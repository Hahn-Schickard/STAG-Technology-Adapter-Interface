#ifndef __TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP
#define __TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP

#include "TechnologyManagerInterface.hpp"

#include <gmock/gmock.h>

namespace Information_Access_Manager {
namespace testing {
class TechnologyManagerInterfaceMock : public TechnologyManagerInterface {
public:
  MOCK_METHOD1(
      registerTechnologyAdapter,
      bool(std::shared_ptr<Technology_Adapter::TechnologyAdapter> adapter));

  MOCK_METHOD1(
      deregisterTechnologyAdapter,
      bool(std::shared_ptr<Technology_Adapter::TechnologyAdapter> adapter));
};
} // namespace testing
} // namespace Information_Access_Manager

#endif //__TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP