#pragma once

#include "ITextureFileLoader.h"

namespace Ravioli {

/// <summary>
/// PNGやJPEGをWindowsの機能で読み、ミップマップまで作るクラス。
/// </summary>
class WicTextureLoader : public ITextureFileLoader {
public:
	bool Load(const std::filesystem::path& filePath, ImageData* result) override;
};

} // namespace Ravioli
