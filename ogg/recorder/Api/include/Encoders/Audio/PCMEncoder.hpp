#pragma once

namespace ogg::rec
{
	enum class PCMFormat
	{
		S16,
		S24,
		F32
	};

	struct PCMEncoder
	{
		PCMFormat m_Format = PCMFormat::S16;
	};
}
