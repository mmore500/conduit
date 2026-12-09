#include <mpi.h>

#define CATCH_CONFIG_MAIN
#include "uitsl/debug/MultiprocessReporter.hpp"

#include "uitsl/mpi/DrainUnmatchedMessagesGuard.hpp"
#include "uitsl/mpi/mpi_guard.hpp"

// defined after mpi_guard, so destroyed before it and drains messages that
// tests left unreceived before MPI_Finalize, which MPICH 4.1+ aborts on
const uitsl::DrainUnmatchedMessagesGuard drain_guard;
