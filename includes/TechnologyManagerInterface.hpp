#ifndef __TECHNOLOGY_MANAGER_INTERFACE_HPP
#define __TECHNOLOGY_MANAGER_INTERFACE_HPP

#include "TechnologyAdapter.hpp"

#include <memory>

namespace Technology_Adapter {
/**
 * @brief TechnologyManagerInterface defines generic methods to add/remove
 * Technology Adapter implementations
 *
 * Implemented in Information Model Manager
 *
 */
struct TechnologyManagerInterface {
  virtual ~TechnologyManagerInterface() = default;

  virtual bool registerTechnologyAdapter(TechnologyAdapterPtr /* adapter */) {
    throw std::runtime_error(
        "Called base implementation of "
        "TechnologyManagerInterface::registerTechnologyAdapter");
  }

  virtual bool deregisterTechnologyAdapter(TechnologyAdapterPtr /* adapter */) {
    throw std::runtime_error(
        "Called base implementation of "
        "TechnologyManagerInterface::deregisterTechnologyAdapter");
  }
};
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_MANAGER_INTERFACE_HPP