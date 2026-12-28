import type { Environment } from "@macrolight/api";
import type { Client } from "./proto/api";
import type { createRenderer } from "./reconciler";

type MacroLightGlobal = {
	client: Client;
	environ: Environment;
	preferences: any;
	navigationContext: any;
	renderer?: ReturnType<typeof createRenderer>;
};

type Global = typeof globalThis & {
	macrolight: MacroLightGlobal;
};

(globalThis as Global).macrolight = {
	environ: {} as any,
	preferences: {} as any,
	client: {} as any,
	navigationContext: undefined as any,
};

export const globalState = (globalThis as Global).macrolight;
