#ifndef __TECHNOLOGY_ADAPTER_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MOCK_HPP

#include "TechnologyAdapter.hpp"

#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {
class TechnologyAdapterMock : public TechnologyAdapter {
public:
  TechnologyAdapterMock(const std::string &name) : TechnologyAdapter(name) {}
  MOCK_METHOD0(interfaceSet, void());
  MOCK_METHOD0(run, void());
};
} // namespace testing
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP