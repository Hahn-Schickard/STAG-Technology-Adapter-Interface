#ifndef __TECHNOLOGY_ADAPTER_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MOCK_HPP

#include "../TechnologyAdapter.hpp"

#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {
class TechnologyAdapterMock : public TechnologyAdapter {
public:
  TechnologyAdapterMock(const std::string& name) : TechnologyAdapter(name) {
    ON_CALL(*this, start).WillByDefault([this]() {
      TechnologyAdapter::start();
    });
  }
  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, stop, (), (override));
  MOCK_METHOD(void, interfaceSet, (), (override));
};
} // namespace testing
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP