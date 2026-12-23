object "test"
{
    code {}
    object "test0"
    {
        code
        {
            function swapn(dupn) -> exchange {}
        }
    }

    object "test1"
    {
        code
        {
            function dupn(exchange) -> swapn {}
        }
    }

    object "test2"
    {
        code
        {
            function exchange(swapn) -> dupn {}
        }
    }

    object "test3"
    {
        code
        {
            let swapn
            let dupn
            let exchange
        }
    }
}
// ====
// EVMVersion: >=amsterdam
// ----
// DeclarationError 5017: (88-123): The identifier "swapn" is reserved and can not be used.
// DeclarationError 5017: (103-107): The identifier "dupn" is reserved and can not be used.
// DeclarationError 5017: (112-120): The identifier "exchange" is reserved and can not be used.
// DeclarationError 5017: (201-236): The identifier "dupn" is reserved and can not be used.
// DeclarationError 5017: (215-223): The identifier "exchange" is reserved and can not be used.
// DeclarationError 5017: (228-233): The identifier "swapn" is reserved and can not be used.
// DeclarationError 5017: (314-349): The identifier "exchange" is reserved and can not be used.
// DeclarationError 5017: (332-337): The identifier "swapn" is reserved and can not be used.
// DeclarationError 5017: (342-346): The identifier "dupn" is reserved and can not be used.
// DeclarationError 5017: (431-436): The identifier "swapn" is reserved and can not be used.
// DeclarationError 5017: (453-457): The identifier "dupn" is reserved and can not be used.
// DeclarationError 5017: (474-482): The identifier "exchange" is reserved and can not be used.
