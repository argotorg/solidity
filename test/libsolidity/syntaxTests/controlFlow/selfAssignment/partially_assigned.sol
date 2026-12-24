contract C {
    struct S { bool f; }
    S s;
    // Unassigned on one incoming path only.
    function f(bool b) internal view {
        S storage x;
        if (b)
            x = s;
        x = x;
        x;
    }
    // Assigned in inline assembly on one incoming path only.
    function g(bool b) internal pure {
        S storage x;
        if (b)
            assembly { x.slot := 0 }
        x = x;
        x;
    }
    // Unassigned only before the first loop iteration.
    function h(uint n) internal view {
        S storage x;
        for (uint k = 0; k < n; k++)
        {
            x = x;
            x = s;
        }
        x = s;
        x;
    }
    // Assigned on all incoming paths.
    function i(bool b) internal view {
        S storage x;
        if (b)
            x = s;
        else
            x = s;
        x = x;
        x;
    }
    // Assigned in inline assembly on all incoming paths.
    function j() internal pure {
        S storage x;
        assembly { x.slot := 0 }
        x = x;
        x;
    }
}
// ----
// Warning 1599: (198-199): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (404-405): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
// Warning 1599: (603-604): Using a self-assignment to initialize a storage pointer is deprecated and scheduled for removal in a future breaking release.
