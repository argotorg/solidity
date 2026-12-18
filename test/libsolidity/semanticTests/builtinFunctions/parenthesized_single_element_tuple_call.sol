library L {
    error E(uint256);
}

contract C {
    error E();
    error EU(uint256);

    function erc7201Paren() public pure returns (bool) {
        return (erc7201)("abc") == erc7201("abc");
    }

    function requireParen(bool c) public pure {
        require(c, (E)());
    }

    function requireParenWithArgs(bool c) public pure {
        require(c, (EU)(1));
    }

    function requireDoubleParenWithArgs(bool c) public pure {
        require(c, ((EU))(2));
    }

    function requireParenMemberAccess(bool c) public pure {
        require(c, (L.E)(1));
    }
}
// ----
// erc7201Paren() -> true
// requireParen(bool): true ->
// requireParenWithArgs(bool): true ->
// requireDoubleParenWithArgs(bool): true ->
// requireParenMemberAccess(bool): true ->
