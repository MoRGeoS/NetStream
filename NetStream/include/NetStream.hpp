#pragma once

#include <NetStream/Writer.hpp>
#include <NetStream/BufferedSink.hpp>
#include <NetStream/NetWriter.hpp>

#include <NetStream/Reader.hpp>
#include <NetStream/BufferedSource.hpp>
#include <NetStream/NetReader.hpp>

namespace NetStream
{
    using BufferedNetWriter = NetWriter<BufferedSink>;
    using BufferedNetReader = NetReader<BufferedSource>;
}
