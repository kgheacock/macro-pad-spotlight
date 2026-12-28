import { spawnSync } from "child_process";

const notifyMacroLight = () => {
	spawnSync("macrolight", ["macrolight://internal/restart-extension-runtime"]);
};

import "./build.mjs";

notifyMacroLight();
