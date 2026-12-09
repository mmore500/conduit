#pragma once
#ifndef UITSL_MPI_DRAINUNMATCHEDMESSAGESGUARD_HPP_INCLUDE
#define UITSL_MPI_DRAINUNMATCHEDMESSAGESGUARD_HPP_INCLUDE

#include "drain_unmatched_messages.hpp"

namespace uitsl {

/**
 * On destruction, receive and discard messages still pending on
 * MPI_COMM_WORLD.
 *
 * Construct after MPI is initialized (e.g., after uitsl::mpi_guard) so that
 * it is destroyed, and drains, before MPI_Finalize.
 */
struct DrainUnmatchedMessagesGuard {

  #ifndef __EMSCRIPTEN__
  ~DrainUnmatchedMessagesGuard() { uitsl::drain_unmatched_messages(); }
  #endif // #ifndef __EMSCRIPTEN__

};

} // namespace uitsl

#endif // #ifndef UITSL_MPI_DRAINUNMATCHEDMESSAGESGUARD_HPP_INCLUDE
