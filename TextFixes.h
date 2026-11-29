/*
 * Copyright (C) 2006-2010 - Frictional Games
 *
 * This file is part of Penumbra Overture.
 *
 * Penumbra Overture is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Penumbra Overture is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Penumbra Overture.  If not, see <http://www.gnu.org/licenses/>.
 */
#ifndef GAME_TEXT_FIXES_H
#define GAME_TEXT_FIXES_H

#include "hpl.h"

using namespace hpl;

// PenumbraRevival: corrects typos in the retail English text after the
// language file is loaded, so the game data itself stays untouched.
// Also adds the text for options PenumbraRevival added, in any language,
// where the language file has no entry for it.
void ApplyTextFixes(cResources *apResources, const tString &asLanguageFile);

#endif // GAME_TEXT_FIXES_H
