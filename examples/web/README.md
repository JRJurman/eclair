# Web

This example is a simple web example that validates the different behaviors of eclair on a web page.

## Instructions

Run `./scripts/build-web.sh` to build the web artifacts.
Then run the python server `python3 excamples/web/eclair-web.py` to start the web app.

## Notes

There is no way to know if a screen reader is running on the web, so options like "Prefer Screen reader" will default to `ariaNotify`, even if one is not running.
