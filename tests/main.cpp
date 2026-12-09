#include <mpi.h>

#define CATCH_CONFIG_MAIN
#include "uitsl/debug/MultiprocessReporter.hpp"

// multithread init disables MPICH 4.1+'s shutdown assert against unhandled messages
#include "uitsl/mpi/mpi_multithread_guard.hpp"
