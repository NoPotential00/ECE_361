# AI usage

OpenAI Codex was used to inspect the assignment, implement and document the kiln controller, and help create tests and scenarios. Review the code and test results and add any other tools or uses before submission. One issue identified during development was that Codex's first report test used `tmpfile()`, which failed in the sandbox; it was changed to use a writable project-local temporary file.
