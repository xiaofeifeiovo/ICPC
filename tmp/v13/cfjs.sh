#!/bin/bash
# Run JavaScript in a Codeforces tab of local Chrome without touching the active tab.
osascript - "$1" <<'OSA'
on run argv
  set js to item 1 of argv
  tell application "Google Chrome"
    repeat with w in windows
      repeat with t in tabs of w
        if URL of t contains "codeforces.com" then
          return execute t javascript js
        end if
      end repeat
    end repeat
  end tell
  return "NO_CF_TAB"
end run
OSA
