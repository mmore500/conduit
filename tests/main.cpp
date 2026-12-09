#include <mpi.h>

#define CATCH_CONFIG_MAIN
#include "uitsl/debug/MultiprocessReporter.hpp"

#include "uitsl/mpi/DrainUnmatchedMessagesGuard.hpp"
#include "uitsl/mpi/mpi_guard.hpp"

// drains messages that tests left unreceived before MPI_Finalize,
// which MPICH 4.1+ aborts on; checks that it is constructed after MPI_Init,
// which ensures it is destroyed before mpi_guard
const uitsl::DrainUnmatchedMessagesGuard drain_guard;
