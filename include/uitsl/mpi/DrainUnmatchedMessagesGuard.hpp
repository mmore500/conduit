#pragma once
#ifndef UITSL_MPI_DRAINUNMATCHEDMESSAGESGUARD_HPP_INCLUDE
#define UITSL_MPI_DRAINUNMATCHEDMESSAGESGUARD_HPP_INCLUDE

#include <mpi.h>

#include "../debug/uitsl_always_assert.hpp"

#include "audited_routines.hpp"
#include "drain_unmatched_messages.hpp"

namespace uitsl {

/**
 * On destruction, receive and discard messages still pending on
 * MPI_COMM_WORLD.
 *
 * Must be constructed after MPI is initialized (e.g., after
 * uitsl::mpi_guard). Objects with static storage are destroyed in reverse
 * order of construction, so a static instance is then destroyed, and drains,
 * before the guard that calls MPI_Finalize.
 */
struct DrainUnmatchedMessagesGuard {

  #ifndef __EMSCRIPTEN__
  DrainUnmatchedMessagesGuard() {
    int initialized{};
    UITSL_Initialized(&initialized);
    uitsl_always_assert(
      initialized,
      "construct DrainUnmatchedMessagesGuard after MPI_Init, "
      "e.g., after uitsl::mpi_guard"
    );
  }

  ~DrainUnmatchedMessagesGuard() {
    int finalized{};
    UITSL_Finalized(&finalized);
    uitsl_always_assert(
      !finalized,
      "DrainUnmatchedMessagesGuard destroyed after MPI_Finalize"
    );
    uitsl::drain_unmatched_messages();
  }
  #endif // #ifndef __EMSCRIPTEN__

};

} // namespace uitsl

#endif // #ifndef UITSL_MPI_DRAINUNMATCHEDMESSAGESGUARD_HPP_INCLUDE
