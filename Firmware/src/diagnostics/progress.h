#pragma once
#include "app_config.h"
#include "domain/types.h"

void progressMark(TaskId task);  // call after meaningful work
MonoMs progressLastMs(TaskId task);
