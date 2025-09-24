#ifndef __TECHNOLOGY_ADAPTER_RESPONSE_REPOSITORY_HPP
#define __TECHNOLOGY_ADAPTER_RESPONSE_REPOSITORY_HPP

#include <Information_Model/Callable.hpp>

#include <memory>
#include <stdexcept>
#include <variant>

namespace Technology_Adapter {

struct PromiseNotFound : public std::out_of_range {
  explicit PromiseNotFound(uintmax_t id)
      : out_of_range("Promised result buffer for call " + std::to_string(id) +
            " not found") {}
};

/**
 * @brief A helper struct utility that provides a mechanism to create and
 * fulfill Information_Model::ResultFuture promises
 *
 * Each instance of this struct provides unique Information_Model::ResultFuture
 * ids within its scope only. This means, that two different PromisedResponses
 * instances can hold Information_Model::ResultFuture with the same ids, but
 * different promise buffers
 */
struct PromisedResponses {
  using Response =
      std::variant<Information_Model::DataVariant, std::exception_ptr>;

  virtual ~PromisedResponses() = default;

  /**
   * @brief Create an Information_Model::ResultFuture promise
   *
   * @return Information_Model::ResultFuture
   */
  virtual Information_Model::ResultFuture promise() = 0;

  /**
   * @brief Create an Information_Model::ResultFuture and fulfil it immediately
   * with a given exception
   *
   * @param exception
   * @return Information_Model::ResultFuture
   */
  virtual Information_Model::ResultFuture promise(
      const std::exception_ptr& exception) = 0;

  /**
   * @brief Try to find a promise for Information_Model::ResultFuture based on a
   * given id and if found, set it with a given response
   *
   * @throws PromiseNotFound - if given id does not point to a stored promise
   *
   * @param id - target Information_Model::ResultFuture promise
   * @param response
   */
  virtual void fulfill(uintmax_t id, const Response& response) = 0;

  /**
   * @brief Fullfil all promises with a given exception
   *
   * @param exception
   */
  virtual void fulfillAll(const std::exception_ptr& exception) = 0;

  virtual size_t size() = 0;
};

using PromisedResponsesPtr = std::shared_ptr<PromisedResponses>;

/**
 * @brief Create a PromisedResponses instance
 *
 * @param threadsafe - if true, creates an instance that allows for simultaneous
 * promise creation and fulfillment, otherwise create an instance that does not
 * provide any threadsafeby guarantees
 * @return PromisedResponsesPtr
 */
PromisedResponsesPtr makeResponseRepository(bool threadsafe = true);
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_RESPONSE_REPOSITORY_HPP
