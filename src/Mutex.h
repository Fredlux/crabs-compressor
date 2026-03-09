#pragma once

// Dummy mutex wrapper for single-threaded access
struct DummyMutex
{
    void enter() const {}
    void exit() const {}
};

static DummyMutex mutex;
