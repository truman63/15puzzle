#pragma once

enum class SelectionState
{
    None,
    Selected
};

enum class Action
{
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    Select,
    Restart,
    Quit,
    None
};