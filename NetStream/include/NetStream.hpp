#pragma once

#include <NetStream/BinaryWriter.hpp>
#include <NetStream/BasicSink.hpp>
#include <NetStream/NetWriter.hpp>

#include <NetStream/BinaryReader.hpp>
#include <NetStream/BasicSource.hpp>
#include <NetStream/NetReader.hpp>

namespace NetStream
{
    using BasicNetWriter = NetWriter<BasicSink>;
    using BasicNetReader = NetReader<BasicSource>;
}
