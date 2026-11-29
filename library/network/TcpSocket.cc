// SPDX-License-Identifier: Zlib
// Copyright (c) 2023-2025 Julien Bernard

#include <gf2/network/TcpSocket.h>

#include <cstring>

#ifdef _WIN32
#  include <winsock2.h>
#  include <ws2tcpip.h>
#else
#  include <netdb.h>
#  include <sys/socket.h>
#  include <sys/types.h>
#endif

#include <gf2/core/Log.h>

#include <gf2/network/Packet.h>

#include "bits/SocketPortability.h"

namespace gf {

  TcpSocket::TcpSocket(const std::string& hostname, const std::string& service, SocketFamily family)
  : Socket(details::native_connect(hostname, service, family))
  {
  }

  TcpSocket::TcpSocket(details::SocketHandle handle)
  : Socket(handle)
  {
  }

  TcpSocket::~TcpSocket()
  {
#ifdef _WIN32
    static constexpr int ReadWrite = SD_BOTH;
#else
    static constexpr int ReadWrite = SHUT_RDWR;
#endif
    ::shutdown(handle(), ReadWrite);
  }

  SocketAddress TcpSocket::remote_address() const
  {
    SocketAddress address;
    auto err = ::getpeername(handle(), address.storage_ptr(), address.length_ptr());

    if (err != 0) {
      Log::error("Could not get the remote address. Reason: {}", details::last_error_string());
    }

    return address;
  }

  SocketResult TcpSocket::send_raw_bytes(std::span<const uint8_t> buffer)
  {
#ifdef MSG_NOSIGNAL
    static constexpr int SendFlags = MSG_NOSIGNAL;
#else
    static constexpr int SendFlags = details::NoFlag;
#endif
    auto ret = ::send(handle(), details::send_pointer(buffer), details::send_length(buffer), SendFlags);

    if (ret == details::InvalidCommunication) {
      if (details::native_would_block(details::last_error_code())) {
        return std::unexpected(SocketStatus::Block);
      }

      Log::error("Error while sending data. Reason: {}", details::last_error_string());
      return std::unexpected(SocketStatus::Error);
    }

    return static_cast<std::size_t>(ret);
  }

  SocketResult TcpSocket::recv_raw_bytes(std::span<uint8_t> buffer)
  {
    auto ret = ::recv(handle(), details::recv_pointer(buffer), details::recv_length(buffer), details::NoFlag);

    if (ret == details::InvalidCommunication) {
      if (details::native_would_block(details::last_error_code())) {
        return std::unexpected(SocketStatus::Block);
      }

      Log::error("Error while receiving data. Reason: {}", details::last_error_string());
      return std::unexpected(SocketStatus::Error);
    }

    if (ret == 0) {
      return std::unexpected(SocketStatus::Close);
    }

    return static_cast<std::size_t>(ret);
  }

  SocketResult TcpSocket::send_bytes(std::span<const uint8_t> buffer)
  {
    const std::size_t buffer_size = buffer.size();

    while (!buffer.empty()) {
      const SocketResult result = send_raw_bytes(buffer);

      if (result) {
        buffer = buffer.subspan(result.value());
      } else {
        if (result.error() != SocketStatus::Block) {
          return result;
        }
      }
    }

    return buffer_size;
  }

  SocketResult TcpSocket::recv_bytes(std::span<uint8_t> buffer)
  {
    const std::size_t buffer_size = buffer.size();

    while (!buffer.empty()) {
      const SocketResult result = recv_raw_bytes(buffer);

      if (result) {
        buffer = buffer.subspan(result.value());
      } else {
        if (result.error() != SocketStatus::Block) {
          return result;
        }
      }
    }

    return buffer_size;
  }

  SocketResult TcpSocket::send_packet(const Packet& packet)
  {
    auto size = static_cast<uint64_t>(packet.size());
    details::SizeHeader header = details::encode_header(size);

    const SocketResult result = send_bytes(header);

    if (!result) {
      return result;
    }

    return send_bytes(packet.as_span());
  }

  SocketResult TcpSocket::recv_packet(Packet& packet)
  {
    details::SizeHeader header;
    const SocketResult result = recv_bytes(header);

    if (!result) {
      return result;
    }

    const uint64_t size = details::decode_header(header);
    packet.ensure_size(static_cast<std::size_t>(size));
    return recv_bytes(packet.as_span());
  }

} // namespace gf
