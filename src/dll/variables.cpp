// Variables that are zero at the start and that no start-up function sets.

volatile long AbortInProgress;          // set when the compilation has to stop: the passes look at it between two steps
