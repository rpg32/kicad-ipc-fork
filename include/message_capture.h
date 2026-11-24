/*
 * This program source code file is part of KiCad, a free EDA CAD application.
 *
 * Copyright The KiCad Developers, see AUTHORS.txt for contributors.
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation, either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef MESSAGE_CAPTURE_H
#define MESSAGE_CAPTURE_H

#include <kicommon.h>
#include <wx/string.h>

/**
 * While an object of this class lives, DisplayError(), DisplayErrorMessage() and
 * DisplayInfoMessage() show nothing; their text is collected here instead.
 *
 * For work done on behalf of an API client.  A modal message box there stops the editor until
 * a person dismisses it (nobody, when the editor runs unattended), and the client that caused
 * it is told nothing.  With a capture in place the handler can return the text as its error.
 *
 * Main thread only, like the dialogs it stands in for.  Captures nest; the innermost collects.
 */
class KICOMMON_API MESSAGE_CAPTURE
{
public:
    MESSAGE_CAPTURE();
    ~MESSAGE_CAPTURE();

    MESSAGE_CAPTURE( const MESSAGE_CAPTURE& ) = delete;
    MESSAGE_CAPTURE& operator=( const MESSAGE_CAPTURE& ) = delete;

    /// The messages collected so far, one per line.
    const wxString& Text() const { return m_text; }

    /// Hand a message to the active capture.  @return false when there is none (show it).
    static bool Capture( const wxString& aText, const wxString& aExtraInfo = wxEmptyString );

private:
    wxString         m_text;
    MESSAGE_CAPTURE* m_previous;
};

#endif // MESSAGE_CAPTURE_H
