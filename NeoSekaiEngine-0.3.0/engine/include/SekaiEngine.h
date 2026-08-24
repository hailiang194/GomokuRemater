/**
 * @file SekaiEngine.h
 * @author Luong The Hai (hailuongthe2000@gmail.com)
 * @brief The header which includes all the needed headers for game engine
 * @version 0.3
 * @date 2026-08-24
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#ifndef _SEKAI_ENGINE_SEKAI_ENGINE_H_
#define _SEKAI_ENGINE_SEKAI_ENGINE_H_

#include "SekaiEngine/BaseType.h"
#include "SekaiEngine/Application.h"
#include "SekaiEngine/Window.h"
#include "SekaiEngine/Event/Event.h"
#include "SekaiEngine/Event/WindowEvent.h"
#include "SekaiEngine/Event/ApplicationEvent.h"
#include "SekaiEngine/Layer/Layer.h"
#include "SekaiEngine/Layer/LayerStack.h"
#include "SekaiEngine/Input.h"
#include "SekaiEngine/Math/Vector.h"
#include "SekaiEngine/Render/RendererAPI.h"
#include "SekaiEngine/Render/Color.h"
#include "SekaiEngine/Render/RenderCommand.h"
#include "SekaiEngine/Render/Renderer.h"
#include "SekaiEngine/Render/Camera.h"
#include "SekaiEngine/Timer.h"
#include "SekaiEngine/Render/Texture.h"
#include "SekaiEngine/Shape/Shape.h"
#include "SekaiEngine/Shape/Circle.h"
#include "SekaiEngine/Shape/Rectangle.h"
#include "SekaiEngine/Render/RenderProperties.h"
#include "SekaiEngine/Render/Params/RenderParams.h"
#include "SekaiEngine/Render/Params/TextureRenderParams.h"
#include "SekaiEngine/Render/Params/RectangleRenderParams.h"
#include "SekaiEngine/Render/Params/CircleRenderParams.h"
#include "SekaiEngine/Math/Utility.h"
#include "SekaiEngine/Render/Font.h"
#include "SekaiEngine/Math/Collision.h"
#include "SekaiEngine/EntryPoint.h"
#include "SekaiEngine/Object/UI.h"
#include "SekaiEngine/Object/TextureUI.h"
#include "SekaiEngine/Object/CircleUI.h"
#include "SekaiEngine/Object/RectangleUI.h"
#include "SekaiEngine/Object/GroupUI.h"
#include "SekaiEngine/Audio/Device.h"
#include "SekaiEngine/Audio/Sound.h"
#include "SekaiEngine/Audio/MusicStream.h"

#include "version.h"

#endif //!_SEKAI_ENGINE_SEKAI_ENGINE_H_
