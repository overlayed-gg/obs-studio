#include "RecordNotifier.hpp"

#include <Helpers/Utility.hpp>
#include <Runes/RecordRoutine.hpp>
#include <Serialization/ByteWriter.hpp>

namespace ogg
{
	RecordNotifier::RecordNotifier(ChannelPipe* pipe, uint32_t channel) :
		m_Channel(channel),
		m_Pipe(pipe)
	{
		OGG_ASSERT(m_Pipe != nullptr);
	}

	RecordNotifier::~RecordNotifier() noexcept
	{
		m_Pipe->CloseChannel(m_Channel);
	}

	void RecordNotifier::OnSaved(const std::string_view& path) const
	{
		ByteWriter writer;
		writer.Write(rec::NotifierRoutine::Saved);
		writer.Write(path);

		m_Pipe->SendPacket(m_Channel, writer.GetBytes());
	}
}
