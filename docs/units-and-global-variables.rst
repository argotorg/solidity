.. index:: ! denomination

**************************************
Units and Globally Available Variables
**************************************

.. index:: ! wei, ! finney, ! szabo, ! gwei, ! ether, ! denomination;ether

Ether Units
===========

A literal number can take a suffix of ``wei``, ``gwei`` or ``ether`` to specify a subdenomination of Ether, where Ether numbers without a postfix are assumed to be Wei.

.. code-block:: solidity
    :force:

    assert(1 wei == 1);
    assert(1 gwei == 1e9);
    assert(1 ether == 1e18);

The only effect of the subdenomination suffix is a multiplication by a power of ten.

.. note::
    The denominations ``finney`` and ``szabo`` have been removed in version 0.7.0.

.. index:: ! seconds, ! minutes, ! hours, ! days, ! weeks, ! years, ! denomination;time

Time Units
==========

Suffixes like ``seconds``, ``minutes``, ``hours``, ``days`` and ``weeks``
after literal numbers can be used to specify units of time where seconds are the base
unit and units are considered naively in the following way:

* ``1 == 1 seconds``
* ``1 minutes == 60 seconds``
* ``1 hours == 60 minutes``
* ``1 days == 24 hours``
* ``1 weeks == 7 days``

Take care if you perform calendar calculations using these units, because
not every year equals 365 days and not even every day has 24 hours
because of `leap seconds <https://en.wikipedia.org/wiki/Leap_second>`_.
Due to the fact that leap seconds cannot be predicted, an exact calendar
library has to be updated by an external oracle.

.. note::
    The suffix ``years`` has been removed in version 0.5.0 due to the reasons above.

These suffixes cannot be applied to variables. For example, if you want to
interpret a function parameter in days, you can in the following way:

.. code-block:: solidity

    function f(uint start, uint daysAfter) public {
        if (block.timestamp >= start + daysAfter * 1 days) {
            // ...
        }
    }

.. _special-variables-functions:

Special Variables and Functions
===============================

There are special variables and functions which always exist in the global
namespace and are mainly used to provide information about the blockchain
or are general-use utility functions.

.. index:: abi, block, coinbase, difficulty, prevrandao, encode, number, block;number, timestamp, block;timestamp, block;basefee, block;blobbasefee, block;slotnum, msg, data, gas, sender, value, gas price, origin


Block and Transaction Properties
--------------------------------

- ``blockhash(uint blockNumber) returns (bytes32)``: hash of the given block when ``blocknumber`` is one of the 256 most recent blocks; otherwise returns zero
- ``blobhash(uint index) returns (bytes32)``: versioned hash of the ``index``-th blob associated with the current transaction.
  A versioned hash consists of a single byte representing the version (currently ``0x01``), followed by the last 31 bytes
  of the SHA256 hash of the KZG commitment (`EIP-4844 <https://eips.ethereum.org/EIPS/eip-4844>`_).
  Returns zero if no blob with the given index exists.
- ``block.basefee`` (``uint``): current block's base fee (`EIP-3198 <https://eips.ethereum.org/EIPS/eip-3198>`_ and `EIP-1559 <https://eips.ethereum.org/EIPS/eip-1559>`_)
- ``block.blobbasefee`` (``uint``): current block's blob base fee (`EIP-7516 <https://eips.ethereum.org/EIPS/eip-7516>`_ and `EIP-4844 <https://eips.ethereum.org/EIPS/eip-4844>`_)
- ``block.chainid`` (``uint``): current chain id
- ``block.coinbase`` (``address payable``): current block miner's address
- ``block.difficulty`` (``uint``): current block difficulty (``EVM < Paris``). For other EVM versions it behaves as a deprecated alias for ``block.prevrandao`` (`EIP-4399 <https://eips.ethereum.org/EIPS/eip-4399>`_ )
- ``block.gaslimit`` (``uint``): current block gaslimit
- ``block.number`` (``uint``): current block number
- ``block.prevrandao`` (``uint``): random number provided by the beacon chain (``EVM >= Paris``)
- ``block.slotnum`` (``uint64``): current beacon chain slot number (`EIP-7843 <https://eips.ethereum.org/EIPS/eip-7843>`_, ``EVM >= Amsterdam``)
- ``block.timestamp`` (``uint``): current block timestamp as seconds since unix epoch
- ``gasleft() returns (uint256)``: remaining gas
- ``msg.data`` (``bytes calldata``): complete calldata
- ``msg.sender`` (``address``): sender of the message (current call)
- ``msg.sig`` (``bytes4``): first four bytes of the calldata (i.e. function identifier)
- ``msg.value`` (``uint``): number of wei sent with the message
- ``tx.gasprice`` (``uint``): gas price of the transaction
- ``tx.origin`` (``address``): sender of the transaction (full call chain)
- The other members of ``tx`` read the frames of a frame transaction (``EVM >= Bogota``, experimental), see :ref:`frame-transactions`.

.. note::
    The values of all members of ``msg``, including ``msg.sender`` and
    ``msg.value`` can change for every **external** function call.
    This includes calls to library functions.

.. note::
    When contracts are evaluated off-chain rather than in context of a transaction included in a
    block, you should not assume that ``block.*`` and ``tx.*`` refer to values from any specific
    block or transaction. These values are provided by the EVM implementation that executes the
    contract and can be arbitrary.

.. note::
    Do not rely on ``block.timestamp`` or ``blockhash`` as a source of randomness,
    unless you know what you are doing.

    Both the timestamp and the block hash can be influenced by miners to some degree.
    Bad actors in the mining community can for example run a casino payout function on a chosen hash
    and just retry a different hash if they did not receive any compensation, e.g. Ether.

    The current block timestamp must be strictly larger than the timestamp of the last block,
    but the only guarantee is that it will be somewhere between the timestamps of two
    consecutive blocks in the canonical chain.

.. note::
    The block hashes are not available for all blocks for scalability reasons.
    You can only access the hashes of the most recent 256 blocks, all other
    values will be zero.

.. note::
    The function ``blockhash`` was previously known as ``block.blockhash``, which was deprecated in
    version 0.4.22 and removed in version 0.5.0.

.. note::
    The function ``gasleft`` was previously known as ``msg.gas``, which was deprecated in
    version 0.4.21 and removed in version 0.5.0.

.. note::
    In version 0.7.0, the alias ``now`` (for ``block.timestamp``) was removed.

.. index::
    single: tx; txtype
    single: tx; nonce
    single: tx; sender
    single: tx; maxpriorityfee
    single: tx; maxfee
    single: tx; blobcount
    single: tx; sighash
    single: tx; framecount
    single: tx; frameindex
    single: tx; stategasleft
    single: tx; frametarget
    single: tx; framegaslimit
    single: tx; framemode
    single: tx; frameflags
    single: tx; framedatalength
    single: tx; framestatus
    single: tx; framescope
    single: tx; frameatomic
    single: tx; framevalue
    single: tx; framestategaslimit
    single: tx; framegasused
    single: tx; framestategasused
    single: tx; framedataword
    single: tx; framedata
    single: tx; hasclaim
    single: tx; approve

.. _frame-transactions:

Frame Transactions
------------------

The members of ``tx`` below give access to frame transactions (`EIP-8141 <https://eips.ethereum.org/EIPS/eip-8141>`_),
so that an account can validate and approve a frame transaction without inline assembly.
They are available starting with the experimental EVM version ``bogota``.
Each one compiles to the instruction named in this section.

Every one of these members halts the EVM exceptionally unless the code runs in a frame transaction, which uses up all
gas of the call. Code that is also called in ordinary transactions has to check first that it was called by the
entry point of a frame, for example with ``msg.sender == address(0xaa)``.
The members that read a frame (``tx.frame...``) halt as well if the frame index is not smaller than ``tx.framecount``.
Apart from ``tx.approve``, all of these members are ``view``. None of them is ``pure``.

The values of the transaction (``TXPARAM``) are members without arguments:

- ``tx.txtype`` (``uint256``): the transaction type
- ``tx.nonce`` (``uint256``): the nonce of the transaction
- ``tx.sender`` (``address``): the sender of the transaction. In a frame transaction ``tx.origin`` is
  the frame caller (the entry point in a default, verify or assert frame, and the sender in a sender frame).
- ``tx.maxpriorityfee`` (``uint256``): the maximum priority fee per gas
- ``tx.maxfee`` (``uint256``): the maximum fee
- ``tx.blobcount`` (``uint256``): the number of blob versioned hashes
- ``tx.sighash`` (``bytes32``): the canonical signature hash of the transaction, which is the message of a claim over the transaction
- ``tx.framecount`` (``uint256``): the number of frames
- ``tx.frameindex`` (``uint256``): the index of the executing frame
- ``tx.stategasleft`` (``uint256``): the state gas left in the executing frame

The members that read a field of a frame (``FRAMEPARAM``) take the index of the frame:

- ``tx.frametarget(uint256 index) returns (address)``: the target of the frame, which is the sender if the frame has no target
- ``tx.framegaslimit(uint256 index) returns (uint256)``: the execution gas limit of the frame
- ``tx.framemode(uint256 index) returns (uint256)``: the mode: ``0`` default, ``1`` verify, ``2`` sender, ``3`` proof, and ``4`` assert (EIP-7906, only in ``@future``)
- ``tx.frameflags(uint256 index) returns (uint256)``: the flags of the frame
- ``tx.framedatalength(uint256 index) returns (uint256)``: the length of the data of the frame, also for a proof frame
- ``tx.framestatus(uint256 index) returns (uint256)``: ``0`` failure, ``1`` success, ``2`` skipped. Halts for the executing frame and for later frames.
- ``tx.framescope(uint256 index) returns (uint256)``: the permitted approval scope, with
  ``0`` for none, ``1`` for payment, ``2`` for execution and ``3`` for both
- ``tx.frameatomic(uint256 index) returns (bool)``: whether the frame's atomic batch flag is set.
  The flag links the frame to the next frame in its batch and is clear on the last frame of a batch.
- ``tx.framevalue(uint256 index) returns (uint256)``: the value of the frame
- ``tx.framestategaslimit(uint256 index) returns (uint256)``: the state gas limit of the frame
- ``tx.framegasused(uint256 index) returns (uint256)``: the execution gas used by the frame. Halts for the executing frame and for later frames.
- ``tx.framestategasused(uint256 index) returns (uint256)``: the state gas used by the frame. Halts for the executing frame and for later frames.

The data of a frame (``FRAMEDATALOAD``, ``FRAMEDATACOPY``) cannot be read while a proof frame executes or from a proof frame:

- ``tx.framedataword(uint256 index, uint256 offset) returns (bytes32)``: a word of the data of the frame, read like ``CALLDATALOAD`` (zero padded at the end)
- ``tx.framedata(uint256 index) returns (bytes memory)``: a copy of the data of the frame in memory

The claim check and the approval:

- ``tx.hasclaim(address verifier, bytes32 key, bytes32 message) returns (bool)`` (``HASCLAIM``): whether a proof frame of the transaction proves a claim
  that ``verifier`` accepted a proof for ``key`` and ``message``.
  The message has to be given. Use ``tx.sighash`` for a claim over the transaction.
- ``tx.approve(uint256 scope)`` and ``tx.approve(uint256 scope, bytes memory data)`` (``APPROVE``): approves ``scope`` (``1`` payment, ``2`` execution, ``3`` both)
  and ends the call frame successfully like ``return``, with no return data or with ``data`` as return data.
  The call reverts if the frame may not approve ``scope``.
  Like ``revert``, the call ends the control flow: code after it is unreachable, and a function that ends in it needs no return statement.
  A function that calls it cannot be ``view`` or ``pure``.

The verify frame for the following account must include the four-byte selector of ``validate()`` in its data.
An account that expects empty verify-frame data can handle the call in ``receive()``.
Compile this example with ``--experimental --evm-version bogota``.

.. The sourcecode directive keeps this example out of the default-target documentation tests.

.. sourcecode:: solidity

    // SPDX-License-Identifier: GPL-3.0
    pragma solidity >=0.9.1 <0.10.0;

    contract Account {
        bytes32 owner;

        function validate() external {
            require(msg.sender == address(0xaa));
            uint256 index = tx.frameindex;
            require(tx.framemode(index) == 1); // a verify frame
            require(tx.hasclaim(address(0x81a3), owner, tx.sighash));
            tx.approve(tx.framescope(index));
        }
    }

.. index::
    single: tx; balancechanges
    single: tx; slotchanges
    single: tx; codechanges
    single: tx; noncechanges
    single: tx; balanceaddress
    single: tx; balancebefore
    single: tx; balanceafter
    single: tx; slotaddress
    single: tx; slotbefore
    single: tx; slotafter
    single: tx; slotkey
    single: tx; codeaddress
    single: tx; codebefore
    single: tx; codeafter
    single: tx; nonceaddress
    single: tx; noncebefore
    single: tx; nonceafter
    single: tx; eventcount
    single: tx; eventaddress
    single: tx; eventtopiccount
    single: tx; eventtopic0
    single: tx; eventtopic1
    single: tx; eventtopic2
    single: tx; eventtopic3
    single: tx; eventdatalength
    single: tx; gasprecharge
    single: tx; gaspayer
    single: tx; eventdata

The transaction trace (`EIP-7906 <https://eips.ethereum.org/EIPS/eip-7906>`_, ``TXTRACE`` and ``EVENTDATACOPY``) requires
the EVM version ``@future``. Its members read the
net difference between the state at the start of the transaction and the current state, and the events of the transaction.
These members halt the EVM exceptionally outside of an assertion frame. Values and counts:

- ``tx.balancechanges``, ``tx.slotchanges``, ``tx.codechanges``, ``tx.noncechanges`` (``uint256``): the number of addresses with a net change of the balance, of (address, slot) pairs with a net change of the storage, of addresses with a net change of the code hash, and of addresses with a net change of the nonce
- ``tx.eventcount`` (``uint256``): the number of events emitted by the transaction
- ``tx.gasprecharge`` (``uint256``): the amount deducted from the gas payer
- ``tx.gaspayer`` (``address``): the address that is charged the gas pre-charge, which is zero before a frame approved payment

The entries of the lists take an index smaller than the matching count; an index out of range halts:

- ``tx.balanceaddress(uint256 index) returns (address)``, ``tx.balancebefore(uint256 index) returns (uint256)``, ``tx.balanceafter(uint256 index) returns (uint256)``
- ``tx.slotaddress(uint256 index) returns (address)``, ``tx.slotbefore(uint256 index) returns (bytes32)``, ``tx.slotafter(uint256 index) returns (bytes32)``, ``tx.slotkey(uint256 index) returns (bytes32)``
- ``tx.codeaddress(uint256 index) returns (address)``, ``tx.codebefore(uint256 index) returns (bytes32)``, ``tx.codeafter(uint256 index) returns (bytes32)``
- ``tx.nonceaddress(uint256 index) returns (address)``, ``tx.noncebefore(uint256 index) returns (uint256)``, ``tx.nonceafter(uint256 index) returns (uint256)``
- ``tx.eventaddress(uint256 index) returns (address)``, ``tx.eventtopiccount(uint256 index) returns (uint256)``, ``tx.eventdatalength(uint256 index) returns (uint256)``
- ``tx.eventtopic0(uint256 index)``, ``tx.eventtopic1(uint256 index)``, ``tx.eventtopic2(uint256 index)``, ``tx.eventtopic3(uint256 index)`` (``bytes32``): a topic of the event. These halt if the event has no such topic.
- ``tx.eventdata(uint256 index) returns (bytes memory)``: a copy of the non-indexed data of the event in memory

.. index:: abi, encoding, packed

ABI Encoding and Decoding Functions
-----------------------------------

- ``abi.decode(bytes memory encodedData, (...)) returns (...)``: ABI-decodes the given data, while the types are given in parentheses as second argument. Example: ``(uint a, uint[2] memory b, bytes memory c) = abi.decode(data, (uint, uint[2], bytes))``
- ``abi.encode(...) returns (bytes memory)``: ABI-encodes the given arguments
- ``abi.encodePacked(...) returns (bytes memory)``: Performs :ref:`packed encoding <abi_packed_mode>` of the given arguments. Note that packed encoding can be ambiguous!
- ``abi.encodeWithSelector(bytes4 selector, ...) returns (bytes memory)``: ABI-encodes the given arguments starting from the second and prepends the given four-byte selector
- ``abi.encodeWithSignature(string memory signature, ...) returns (bytes memory)``: Equivalent to ``abi.encodeWithSelector(bytes4(keccak256(bytes(signature))), ...)``
- ``abi.encodeCall(function functionPointer, (...)) returns (bytes memory)``: ABI-encodes a call to ``functionPointer`` with the arguments found in the tuple. Performs a full type-check, ensuring the types match the function signature. Result equals ``abi.encodeWithSelector(functionPointer.selector, (...))``

.. note::
    These encoding functions can be used to craft data for external function calls without actually
    calling an external function. Furthermore, ``keccak256(abi.encodePacked(a, b))`` is a way
    to compute the hash of structured data (although be aware that it is possible to
    craft a "hash collision" using different function parameter types).

See the documentation about the :ref:`ABI <ABI>` and the
:ref:`tightly packed encoding <abi_packed_mode>` for details about the encoding.

.. index:: bytes members

Members of bytes
----------------

- ``bytes.concat(...) returns (bytes memory)``: :ref:`Concatenates variable number of bytes and bytes1, ..., bytes32 arguments to one byte array<bytes-concat>`

.. index:: string members

Members of string
-----------------

- ``string.concat(...) returns (string memory)``: :ref:`Concatenates variable number of string arguments to one string array<string-concat>`


.. index:: assert, revert, require

Error Handling
--------------

See the dedicated section on :ref:`assert and require<assert-and-require>` for
more details on error handling and when to use which function.

``assert(bool condition)``
    causes a Panic error and thus state change reversion if the condition is not met - to be used for internal errors.

``require(bool condition)``
    reverts if the condition is not met - to be used for errors in inputs or external components.

``require(bool condition, string memory message)``
    reverts if the condition is not met - to be used for errors in inputs or external components. Also provides an error message.

``revert()``
    abort execution and revert state changes

``revert(string memory reason)``
    abort execution and revert state changes, providing an explanatory string

.. index:: keccak256, ripemd160, sha256, ecrecover, addmod, mulmod, cryptography, erc7201,

.. _mathematical-and-cryptographic-functions:

Mathematical and Cryptographic Functions
----------------------------------------

``addmod(uint x, uint y, uint k) returns (uint)``
    compute ``(x + y) % k`` where the addition is performed with arbitrary precision and does not wrap around at ``2**256``. Assert that ``k != 0`` starting from version 0.5.0.

``mulmod(uint x, uint y, uint k) returns (uint)``
    compute ``(x * y) % k`` where the multiplication is performed with arbitrary precision and does not wrap around at ``2**256``. Assert that ``k != 0`` starting from version 0.5.0.

``keccak256(bytes memory) returns (bytes32)``
    compute the Keccak-256 hash of the input

.. note::

    There used to be an alias for ``keccak256`` called ``sha3``, which was removed in version 0.5.0.

``sha256(bytes memory) returns (bytes32)``
    compute the SHA-256 hash of the input

``ripemd160(bytes memory) returns (bytes20)``
    compute RIPEMD-160 hash of the input

``ecrecover(bytes32 hash, uint8 v, bytes32 r, bytes32 s) returns (address)``
    recover the address associated with the public key from elliptic curve signature or return zero on error.
    The function parameters correspond to ECDSA values of the signature:

    * ``r`` = first 32 bytes of signature
    * ``s`` = second 32 bytes of signature
    * ``v`` = final 1 byte of signature

    ``ecrecover`` returns an ``address``, and not an ``address payable``. See :ref:`address payable<address>` for
    conversion, in case you need to transfer funds to the recovered address.

    For further details, read `example usage <https://ethereum.stackexchange.com/questions/1777/workflow-on-signing-a-string-with-private-key-followed-by-signature-verificatio>`_.

.. warning::

    If you use ``ecrecover``, be aware that a valid signature can be turned into a different valid signature without
    requiring knowledge of the corresponding private key. In the Homestead hard fork, this issue was fixed
    for _transaction_ signatures (see `EIP-2 <https://eips.ethereum.org/EIPS/eip-2#specification>`_), but
    the ecrecover function remained unchanged.

    This is usually not a problem unless you require signatures to be unique or use them to identify items.
    OpenZeppelin has an `ECDSA helper library <https://docs.openzeppelin.com/contracts/4.x/api/utils#ECDSA>`_ that you can use as a wrapper for ``ecrecover`` without this issue.

.. note::

    When running ``sha256``, ``ripemd160`` or ``ecrecover`` on a *private blockchain*, you might encounter Out-of-Gas. This is because these functions are implemented as "precompiled contracts" and only really exist after they receive the first message (although their contract code is hardcoded). Messages to non-existing contracts are more expensive and thus the execution might run into an Out-of-Gas error. A workaround for this problem is to first send Wei (1 for example) to each of the contracts before you use them in your actual contracts. This is not an issue on the main or test net.

``erc7201(string memory id) returns (uint)``
    compute the base slot of a storage namespace of a given ``id`` according to the ``erc7201`` formula defined by `ERC-7201 <https://eips.ethereum.org/EIPS/eip-7201>`_.
    The formula is equivalent to ``keccak256(keccak256(id) - 1) & ~0xff``.
    The builtin accepts arbitrary strings, including ones containing whitespace.
    The function can be used in compile-time context.

.. index:: balance, codehash, send, transfer, call, callcode, delegatecall, staticcall

.. _address_related:

Members of Address Types
------------------------
These members are explained in more detail in the section on :ref:`members of address <members-of-addresses>`.

``<address>.balance`` (``uint256``)
    balance of the :ref:`address` in Wei

``<address>.code`` (``bytes memory``)
    code at the :ref:`address` (can be empty)

``<address>.codehash`` (``bytes32``)
    the codehash of the :ref:`address`

``<address payable>.transfer(uint256 amount)``
    send given amount of Wei to :ref:`address`, reverts on failure, forwards 2300 gas stipend, not adjustable

``<address payable>.send(uint256 amount) returns (bool)``
    send given amount of Wei to :ref:`address`, returns ``false`` on failure, forwards 2300 gas stipend, not adjustable

.. warning::
    ``send()`` and ``transfer()`` are deprecated and scheduled for removal.
    See the section on :ref:`send <send-address-member>` and :ref:`transfer <balance-transfer-address-members>` for more information.

``<address>.call(bytes memory) returns (bool, bytes memory)``
    issue low-level ``CALL`` with the given payload, returns success condition and return data,
    forwards all available gas (subject to additional limits imposed by some EVM versions), adjustable

``<address>.delegatecall(bytes memory) returns (bool, bytes memory)``
    issue low-level ``DELEGATECALL`` with the given payload, returns success condition and return data,
    forwards all available gas (subject to additional limits imposed by some EVM versions), adjustable

``<address>.staticcall(bytes memory) returns (bool, bytes memory)``
    issue low-level ``STATICCALL`` with the given payload, returns success condition and return data,
    forwards all available gas (subject to additional limits imposed by some EVM versions), adjustable

For more information, see the section on :ref:`address`.

.. warning::
    You should avoid using ``.call()`` whenever possible when executing another contract function as it bypasses type checking,
    function existence check, and argument packing.

.. warning::
    There are some dangers in using ``send``: The transfer fails if the call stack depth is at 1024
    (this can always be forced by the caller) and it also fails if the recipient runs out of gas. So in order
    to make safe Ether transfers, always check the return value of ``send``, use ``transfer`` or even better:
    Use a pattern where the recipient withdraws the Ether.

.. warning::
    Due to the fact that the EVM considers a call to a non-existing contract to always succeed,
    Solidity includes an extra check using the ``extcodesize`` opcode when performing external calls.
    This ensures that the contract that is about to be called either actually exists (it contains code)
    or an exception is raised.

    The low-level calls which operate on addresses rather than contract instances (i.e. ``.call()``,
    ``.delegatecall()``, ``.staticcall()``, ``.send()`` and ``.transfer()``) **do not** include this
    check, which makes them cheaper in terms of gas but also less safe.

.. note::
   Prior to version 0.5.0, Solidity allowed address members to be accessed by a contract instance, for example ``this.balance``.
   This is now forbidden and an explicit conversion to address must be done: ``address(this).balance``.

.. note::
   If state variables are accessed via a low-level delegatecall, the storage layout of the two contracts
   must align in order for the called contract to correctly access the storage variables of the calling contract by name.
   This is of course not the case if storage pointers are passed as function arguments as in the case for
   the high-level libraries.

.. note::
    Prior to version 0.5.0, ``.call``, ``.delegatecall`` and ``.staticcall`` only returned the
    success condition and not the return data.

.. note::
    Prior to version 0.5.0, there was a member called ``callcode`` with similar but slightly different
    semantics than ``delegatecall``.


.. index:: this, selfdestruct, super

Contract-related
----------------

``this`` (current contract's type)
    The current contract, explicitly convertible to :ref:`address`

``super``
    A contract one level higher in the inheritance hierarchy

``selfdestruct(address payable recipient)``
    Destroy the current contract, sending its funds to the given :ref:`address`
    and end execution.
    Note that ``selfdestruct`` has some peculiarities inherited from the EVM:

    - the receiving contract's receive function is not executed.
    - the contract is only really destroyed at the end of the transaction and ``revert`` s might "undo" the destruction.

Furthermore, all functions of the current contract are callable directly including the current function.

.. warning::
    From ``EVM >= Cancun`` onwards, ``selfdestruct`` will **only** send all Ether in the account to the given recipient and not destroy the contract.
    However, when ``selfdestruct`` is called in the same transaction that creates the contract calling it,
    the behaviour of ``selfdestruct`` before Cancun hardfork (i.e., ``EVM <= Shanghai``) is preserved and will destroy the current contract,
    deleting any data, including storage keys, code and the account itself.
    See `EIP-6780 <https://eips.ethereum.org/EIPS/eip-6780>`_ for more details.

    The new behaviour is the result of a network-wide change that affects all contracts present on
    the Ethereum mainnet and testnets.
    It is important to note that this change is dependent on the EVM version of the chain on which
    the contract is deployed.
    The ``--evm-version`` setting used when compiling the contract has no bearing on it.

    Also, note that the ``selfdestruct`` opcode has been deprecated in Solidity version 0.8.18,
    as recommended by `EIP-6049 <https://eips.ethereum.org/EIPS/eip-6049>`_.
    The deprecation is still in effect and the compiler will still emit warnings on its use.
    Any use in newly deployed contracts is strongly discouraged even if the new behavior is taken into account.
    Future changes to the EVM might further reduce the functionality of the opcode.

.. index:: setselfdelegate, delegation indicator, EIP-7702, EIP-7851
.. _setselfdelegate:

``setselfdelegate(address delegate)``
    Sets the delegate of the current account to ``delegate``, makes the delegation ECDSA-disabled,
    and ends the current call frame cleanly with empty return data, like ``return``
    (`EIP-7851 <https://eips.ethereum.org/EIPS/eip-7851>`_, Bogota and later, experimental,
    opcode ``0xa7``, 100 gas for every attempt plus 9,000 gas when the pending indicator changes).
    Earlier EVM versions leave the name available to user code.

    The instruction acts on the account that executes it and reads the raw code that is stored for that account,
    not the code it runs. It halts the EVM exceptionally, using up the gas of the call, in a static call,
    when ``delegate`` is the zero address, or unless that raw code is
    a delegation indicator of 23 bytes that starts with ``0xef0100`` (EIP-7702) or ``0xef0101`` (EIP-7851).
    Contracts, empty accounts and accounts under construction therefore always halt.
    A contract can call the function meaningfully only when it runs as the delegate of an account: an externally owned
    account that delegated to it with EIP-7702, or an account that was delegated this way earlier.
    ``address(this)`` is then the account and not the contract, and the contract's code is reached by the account
    through its delegation indicator.

    Otherwise the call records ``0xef0101 || delegate`` as the pending delegation indicator of the account
    and exits the current call frame cleanly with empty return data, so control does not return to the caller
    within the same EVM call.
    The code is written when the top-level frame ends without reverting: at the end of the transaction, or of each frame of a frame
    transaction. Within that top-level frame, calls to the account and code introspection with ``extcodesize``,
    ``extcodehash`` and ``extcodecopy`` still see the previous delegation indicator. Later top-level frames
    observe the new delegation. A revert or an exceptional halt discards the pending change.
    A later call replaces a pending change that was recorded earlier in the same frame.

    Once the indicator starts with ``0xef0101``, the original ECDSA key of the account can no longer sign transactions or EIP-7702
    authorizations for it. This cannot be undone, but the delegate can be changed again by calling the function from the code
    of the delegate. The ``ecrecover`` precompile is not part of EIP-7851: whether it still returns the address of an ECDSA-disabled
    account is decided by `EIP-8151 <https://eips.ethereum.org/EIPS/eip-8151>`_.

.. note::
    Prior to version 0.5.0, there was a function called ``suicide`` with the same
    semantics as ``selfdestruct``.

.. index:: type, creationCode, runtimeCode

.. _meta-type:

Type Information
----------------

The expression ``type(X)`` can be used to retrieve information about the type
``X``. Currently, there is limited support for this feature (``X`` can be either
a contract or an integer type) but it might be expanded in the future.

The following properties are available for a contract type ``C``:

``type(C).name``
    The name of the contract.

``type(C).creationCode``
    Memory byte array that contains the creation bytecode of the contract.
    This can be used in inline assembly to build custom creation routines,
    especially by using the ``create2`` opcode.
    This property can **not** be accessed in the contract itself or any
    derived contract. It causes the bytecode to be included in the bytecode
    of the call site and thus circular references like that are not possible.

``type(C).runtimeCode``
    Memory byte array that contains the runtime bytecode of the contract.
    This is the code that is usually deployed by the constructor of ``C``.
    If ``C`` has a constructor that uses inline assembly, this might be
    different from the actually deployed bytecode. Also note that libraries
    modify their runtime bytecode at time of deployment to guard against
    regular calls.
    The same restrictions as with ``.creationCode`` also apply for this
    property.

In addition to the properties above, the following properties are available
for an interface type ``I``:

``type(I).interfaceId``
    A ``bytes4`` value containing the `EIP-165 <https://eips.ethereum.org/EIPS/eip-165>`_
    interface identifier of the given interface ``I``. This identifier is defined as the ``XOR`` of all
    function selectors defined within the interface itself - excluding all inherited functions.

The following properties are available for an integer type ``T``:

``type(T).min``
    The smallest value representable by type ``T``.

``type(T).max``
    The largest value representable by type ``T``.

Reserved Keywords
=================

These keywords are reserved in Solidity. They might become part of the syntax in the future:

``after``, ``alias``, ``apply``, ``auto``, ``byte``, ``case``, ``copyof``, ``default``,
``define``, ``final``, ``implements``, ``in``, ``inline``, ``let``, ``macro``, ``match``,
``mutable``, ``null``, ``of``, ``partial``, ``promise``, ``reference``, ``relocatable``,
``sealed``, ``sizeof``, ``static``, ``supports``, ``switch``, ``typedef``, ``typeof``,
``var``.

.. note::
    The following identifiers will become keywords in the future and will no longer be usable as names:
    ``at``, ``error``, ``layout``, ``leave``, ``super``, ``transient``, ``this``.

    There are also names which will be considered Yul reserved identifiers in the future:
    ``approve``, ``basefee``, ``blobbasefee``, ``blobhash``, ``clz``, ``dupn``, ``eventdatacopy``,
    ``exchange``, ``framedatacopy``, ``framedataload``, ``frameparam``, ``hasclaim``, ``mcopy``,
    ``memoryguard``, ``prevrandao``, ``setselfdelegate``, ``slotnum``, ``swapn``, ``tload``, ``tstore``,
    ``txparam``, ``txtrace``.

