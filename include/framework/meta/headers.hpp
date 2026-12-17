#ifndef __FRAMEWORK_META_HEADERS
#define __FRAMEWORK_META_HEADERS


#include "framework/meta/system.hpp"
#include "framework/meta/defines.hpp"
#include "framework/meta/forward.hpp"

#ifdef SUPPORT_STEAM
#include "framework/steamapi/steam_api.h"
#include "framework/steamapi/steam_api_flat.h"
#endif /* SUPPORT_STEAM */

#include "framework/string/pair.hpp"
#include "framework/string/pair.inl"
#include "framework/string/string.hpp"
#include "framework/string/option.hpp"
#include "framework/string/statistic.hpp"
#include "framework/string/check.hpp"
#include "framework/string/color.hpp"
#include "framework/string/utf8.hpp"

#include "framework/log/log.hpp"
#include "framework/log/pair.hpp"

#include "framework/misc/arch.hpp"
#include "framework/misc/compat.hpp"
#include "framework/misc/sfml.hpp"
#include "framework/misc/flag.hpp"
#include "framework/misc/handler.hpp"
#include "framework/misc/list.hpp"
#include "framework/misc/file.hpp"
#include "framework/misc/score.hpp"

#include "framework/random/random.hpp"
#include "framework/random/item.hpp"
#include "framework/random/item.inl"
#include "framework/random/list.hpp"
#include "framework/random/list.inl"
#include "framework/random/shuffle.inl"

#include "framework/math/math.hpp"
#include "framework/math/interval.hpp"
#include "framework/math/interval.inl"
#include "framework/math/vector.hpp"
#include "framework/math/line.hpp"
#include "framework/math/orientation.hpp"
#include "framework/math/direction.hpp"
#include "framework/math/pair.hpp"
#include "framework/math/rect.hpp"

#include "framework/html/html.hpp"
#include "framework/html/include.hpp"
#include "framework/html/list.hpp"
#include "framework/html/link.hpp"
#include "framework/html/section.hpp"
#include "framework/html/table.hpp"

#include "framework/json/array.hpp"
#include "framework/json/branch.hpp"
#include "framework/json/property.hpp"
#include "framework/json/merge.hpp"
#include "framework/json/macros.hpp"

#include "framework/datamodel/attr.hpp"
#include "framework/datamodel/trait.hpp"
#include "framework/datamodel/class.hpp"
#include "framework/datamodel/type.hpp"
#include "framework/datamodel/container.hpp"
#include "framework/datamodel/links.hpp"
#include "framework/datamodel/check.hpp"
#include "framework/datamodel/default.hpp"
#include "framework/datamodel/preprocessor.hpp"
#include "framework/datamodel/docs.hpp"
#include "framework/datamodel/datamodel.hpp"
#include "framework/datamodel/pair.hpp"

#include "framework/control/joystick.hpp"
#include "framework/control/key.hpp"
#include "framework/control/pad.hpp"
#include "framework/control/pair.hpp"

#include "framework/time/timer.hpp"
#include "framework/time/pulse.hpp"
#include "framework/time/framer.hpp"
#include "framework/time/animation.hpp"

#include "framework/gfx/style.hpp"
#include "framework/gfx/shader.hpp"
#include "framework/gfx/rectangle.hpp"
#include "framework/gfx/sprite.hpp"
#include "framework/gfx/slideshow.hpp"
#include "framework/gfx/sheet.hpp"
#include "framework/gfx/layer.hpp"
#include "framework/gfx/background.hpp"

#include "framework/platform/config.hpp"
#include "framework/platform/entry.hpp"
#include "framework/platform/leaderboard.hpp"
#include "framework/platform/pair.hpp"

#ifdef SUPPORT_STEAM
#include "framework/platform/steam/leaderboard.hpp"
#include "framework/platform/steam/steam.hpp"
#endif /* SUPPORT_STEAM */

#include "framework/manager/language.hpp"
#include "framework/manager/render.hpp"
#include "framework/manager/music.hpp"
#include "framework/manager/sound.hpp"
#include "framework/manager/time.hpp"
#include "framework/manager/platform.hpp"

#include "framework/text/align.hpp"
#include "framework/text/draw.hpp"
#include "framework/text/style.hpp"
#include "framework/text/text.hpp"

#include "framework/particle/particle.hpp"
#include "framework/particle/system.hpp"

#endif
