/*
	This file is part of solidity.

	solidity is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	solidity is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with solidity.  If not, see <http://www.gnu.org/licenses/>.
*/
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <libsolidity/interface/StandardCompiler.h>
#include <libsolidity/interface/input/CompilerInput.h>
#include <libsolidity/interface/input/CompilerInputJSON.h>
#include <libsolidity/interface/output/CompilerOutput.h>
#include <libsolidity/interface/output/CompilerOutputJSON.h>
#include <libsolidity/util/SoltestErrors.h>

#include <libsolutil/JSON.h>

#include <boost/asio.hpp>
#include <boost/process/v2.hpp>
#include <boost/process/v2/process.hpp>
#include <boost/process/v2/stdio.hpp>

#include <chrono>
#include <string>

namespace solidity::frontend::test
{

using namespace solidity::frontend::input;
using namespace output;

/**
 * Adapter that delegates compilation to the in-process StandardCompiler.
 */
class InternalCompilerAdapter
{
public:
	InternalCompilerAdapter() = default;

	/// Compiles the given input using the in-process StandardCompiler and
	/// @returns the deserialized CompilerOutput.
	CompilerOutput compile(CompilerInput const& _input)
	{
		Json jsonInput = _input;
		Json jsonOutput = StandardCompiler{}.compile(jsonInput);
		return jsonOutput.get<CompilerOutput>();
	}
};

/**
 * Adapter that delegates compilation to a solc-compatible binary via an external process.
 */
class ExternalCompilerAdapter
{
public:
	explicit ExternalCompilerAdapter(
		boost::filesystem::path _path,
		std::chrono::seconds _timeout = std::chrono::seconds{30}
	):
		m_externalPath(std::move(_path)),
		m_timeout(_timeout)
	{}

	/// Compiles the given input by spawning an external compiler process and
	/// communicating via stdin/stdout, then @returns the deserialized CompilerOutput.
	CompilerOutput compile(CompilerInput const& _input)
	{
		namespace bp = boost::process::v2;
		namespace asio = boost::asio;

		asio::io_context ioCtx{};
		asio::writable_pipe stdinPipe{ioCtx};
		asio::readable_pipe stdoutPipe{ioCtx};

		auto spawn = [&]() -> bp::process
		{
			// NOTE: Wrap the launch in an error-code launcher call AND catch; depending on the
			// boost version the launcher may throw `bp::process_error` (e.g. for a missing or
			// non-executable binary) despite the error-code overload. Surface it as the
			// intended assertion either way.
			try
			{
				boost::system::error_code error{};
				auto child = bp::default_process_launcher()(
					ioCtx,
					error,
					m_externalPath,
					std::vector<std::string>{"--standard-json"},
					bp::process_stdio{stdinPipe, stdoutPipe, {}}
				);
				soltestAssert(!error, "Failed to launch the external compiler '" + m_externalPath.string() + "'.");
				return child;
			}
			catch (boost::system::system_error const&)
			{
				soltestAssert(false, "Failed to launch the external compiler '" + m_externalPath.string() + "'.");
			}
		};

		auto write = [&](auto& _stdinPipe, CompilerInput const& _input) -> void
		{
			boost::system::error_code error{};
			Json input = _input;
			asio::write(_stdinPipe, asio::buffer(input.dump()), error);
			_stdinPipe.close();
			soltestAssert(!error, "Error writing to the external compiler's stdin.");
		};

		auto read = [&](auto& _stdoutPipe, auto& _child) -> std::string
		{
			std::string output{};
			boost::system::error_code error{};
			asio::steady_timer timer{ioCtx, m_timeout};

			asio::async_read(_stdoutPipe, asio::dynamic_buffer(output),
				[&error, &timer](auto const& _errorCode, size_t) {
					error = _errorCode;
					timer.cancel();
				}
			);
			timer.async_wait([&_child, &timer](auto const& _errorCode) {
				if (_errorCode != asio::error::operation_aborted)
				{
					_child.request_exit();
					timer.cancel();
				}
			});
			ioCtx.run();

			if (timer.expiry() <= asio::steady_timer::clock_type::now())
				soltestAssert(false, "External compiler '" + m_externalPath.string() + "' timed out after " + std::to_string(m_timeout.count()) + " seconds.");
			soltestAssert(!error || error == asio::error::eof, "Error reading from the external compiler's stdout.");

			return output;
		};

		auto parse = [&](auto& _child, std::string _output) -> CompilerOutput
		{
			_child.wait();
			auto const exitCode = _child.exit_code();

			// Strip trailing line breaks before parsing.
			_output.resize(_output.find_last_not_of("\r\n") + 1);

			// NOTE: The payload is preferred over the exit code: solc-compatible binaries may
			// report compilation problems inside the standard JSON document itself, so the
			// exit code is only meaningful when the payload cannot be parsed.
			try
			{
				output::NlohmannParser parser{};
				return output::extract<CompilerOutput>(parser, _output);
			}
			catch (std::exception const&)
			{
				soltestAssert(
					exitCode == 0,
					"External compiler exited unexpectedly with code '" + std::to_string(exitCode) + "'"
				);
				throw;
			}
		};

		auto solc = spawn();
		write(stdinPipe, _input);
		auto output = read(stdoutPipe, solc);

		return parse(solc, std::move(output));
	}

private:
	/// Path to the binary that complies to solc's JSON input / output behaviour.
	boost::filesystem::path m_externalPath;
	/// Maximum time to wait for the external compiler to respond.
	std::chrono::seconds m_timeout;
};

}
