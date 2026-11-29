import { spawnSync } from "child_process";

const notifyVicinae = () => {
	spawnSync("macrolight", ["macrolight://internal/restart-extension-runtime"]);
};

import "./build.mjs";

notifyVicinae();
