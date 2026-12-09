#pragma once
#ifndef UITSL_MPI_DRAIN_UNMATCHED_MESSAGES_HPP_INCLUDE
#define UITSL_MPI_DRAIN_UNMATCHED_MESSAGES_HPP_INCLUDE

#include <cstddef>
#include <vector>

#include <mpi.h>

#include "audited_routines.hpp"

namespace uitsl {

/**
 * Receive and discard every message still pending on comm.
 *
 * Collective over comm. Call once all ranks have stopped sending, e.g.,
 * just before MPI_Finalize, so that MPICH 4.1+ does not abort on unmatched
 * messages when it frees the communicator.
 *
 * @return number of messages discarded on this rank.
 */
inline size_t drain_unmatched_messages(MPI_Comm comm = MPI_COMM_WORLD) {

  size_t local_total{};
  int global_drained{};
  do {
    // wait until every rank has stopped sending
    UITSL_Barrier(comm);

    int local_drained{};
    int flag{};
    MPI_Status status;
    while (
      UITSL_Iprobe(MPI_ANY_SOURCE, MPI_ANY_TAG, comm, &flag, &status), flag
    ) {
      int num_bytes{};
      UITSL_Get_count(&status, MPI_BYTE, &num_bytes);
      std::vector<std::byte> buffer(num_bytes);
      UITSL_Recv(
        buffer.data(), num_bytes, MPI_BYTE,
        status.MPI_SOURCE, status.MPI_TAG, comm, MPI_STATUS_IGNORE
      );
      ++local_drained;
    }
    local_total += local_drained;

    // messages may still be in flight after the barrier,
    // so repeat until no rank finds anything
    UITSL_Allreduce(
      &local_drained, &global_drained, 1, MPI_INT, MPI_SUM, comm
    );
  } while (global_drained);

  return local_total;

}

} // namespace uitsl

#endif // #ifndef UITSL_MPI_DRAIN_UNMATCHED_MESSAGES_HPP_INCLUDE
