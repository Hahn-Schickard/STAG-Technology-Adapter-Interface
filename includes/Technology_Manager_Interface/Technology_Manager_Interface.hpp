#ifndef __TECHNOLOGY_MANAGER_INTERFACE_HPP
#define __TECHNOLOGY_MANAGER_INTERFACE_HPP

#include "Technology_Adapter.hpp"
#include <memory>

namespace Information_Access_Manager {
class Technology_Manager_Interface {
  virtual bool
  registerTechnologyAdapter(std::shared_ptr<Technology_Adapter> adapter) = 0;
  virtual bool
  deregisterTechnologyAdapter(std::shared_ptr<Technology_Adapter> adapter) = 0;
  virtual ~Technology_Manager_Interface() = default;
};
} // namespace Information_Access_Manager

#endif //__TECHNOLOGY_MANAGER_INTERFACE_HPP