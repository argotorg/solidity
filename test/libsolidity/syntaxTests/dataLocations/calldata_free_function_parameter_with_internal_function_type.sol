struct S { function() internal f; }

function free(S calldata) pure {}
// ----
// TypeError 4145: (51-61): Internal function types cannot be stored in calldata.
