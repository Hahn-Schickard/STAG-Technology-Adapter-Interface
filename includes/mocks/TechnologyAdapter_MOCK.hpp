#ifndef __TECHNOLOGY_ADAPTER_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MOCK_HPP

#include "../TechnologyAdapterInterface.hpp"

#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {
struct TechnologyAdapterInterfaceMock : public TechnologyAdapterInterface {
  TechnologyAdapterInterfaceMock(const std::string& name)
      : TechnologyAdapterInterface(name) {
    ON_CALL(*this, start).WillByDefault([this]() {
      TechnologyAdapterInterface::start();
    });
  }

  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, stop, (), (override));
  MOCK_METHOD(void, interfaceSet, (), (override));
};

using TAI_Mock = TechnologyAdapterInterfaceMock;
using TAI_MockPtr = std::shared_ptr<TAI_Mock>;
} // namespace testing
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_MANAGER_INTERFACE_MOCK_HPP