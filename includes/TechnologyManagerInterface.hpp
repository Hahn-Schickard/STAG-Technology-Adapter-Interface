#ifndef __TECHNOLOGY_MANAGER_INTERFACE_HPP
#define __TECHNOLOGY_MANAGER_INTERFACE_HPP

#include "TechnologyAdapter.hpp"
#include <memory>

namespace Technology_Adapter {
class TechnologyManagerInterface {
public:
  virtual bool
      registerTechnologyAdapter(TechnologyAdapterPtr /* adapter */) = 0;
  virtual bool
      deregisterTechnologyAdapter(TechnologyAdapterPtr /* adapter */) = 0;
  virtual ~TechnologyManagerInterface() = default;
};
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_MANAGER_INTERFACE_HPP