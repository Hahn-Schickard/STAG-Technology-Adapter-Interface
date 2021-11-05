#ifndef __TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP
#define __TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP

#include "../TechnologyManagerInterface.hpp"

#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {
class TechnologyManagerInterfaceMock : public TechnologyManagerInterface {
public:
  MOCK_METHOD(bool, registerTechnologyAdapter,
              (TechnologyAdapterPtr /* adapter */), (override));

  MOCK_METHOD(bool, deregisterTechnologyAdapter,
              (TechnologyAdapterPtr /* adapter */), (override));
};
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP