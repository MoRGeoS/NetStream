#pragma once

#include <NetStream/Writer.hpp>
#include <NetStream/BufferedSink.hpp>
#include <NetStream/NetWriter.hpp>

#include <NetStream/Reader.hpp>
#include <NetStream/BufferedSource.hpp>
#include <NetStream/NetReader.hpp>

namespace NetStream
{
    using BufferedWriter = Writer<BufferedSink>;
    using BufferedReader = Reader<BufferedSource>;

    using BufferedNetWriter = NetWriter<BufferedSink>;
    using BufferedNetReader = NetReader<BufferedSource>;
}
