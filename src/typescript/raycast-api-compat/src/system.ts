import * as macrolight from "@macrolight/api";
import type { PathLike } from "fs";

export type RaycastApplication = {
	name: string;
	path: string;
	bundleId: string;
	localizedName: string;
	windowsAppId: string;
};

export const transformApp = (app: macrolight.Application): RaycastApplication => {
	return {
		bundleId: app.id,
		name: app.name,
		path: app.path,
		localizedName: app.name,
		windowsAppId: app.id,
	};
};

export const getApplications = async (
	path?: PathLike,
): Promise<RaycastApplication[]> => {
	const apps = await macrolight.getApplications(path?.toString());

	return apps.map<RaycastApplication>(transformApp);
};

export const getDefaultApplication = async (
	path: PathLike,
): Promise<RaycastApplication> => {
	return transformApp(await macrolight.getDefaultApplication(path.toString()));
};

export const getFrontmostApplication =
	async (): Promise<RaycastApplication> => {
		return transformApp(await macrolight.getFrontmostApplication());
	};

export const captureException = (exception: unknown): void => {
	// maybe one day, if we have a developer hub...
	console.error("captureException called on", exception);
};

export const showInFinder = (path: PathLike) =>
	macrolight.showInFileBrowser(path, { select: true });

export const getSelectedFinderItems = async (): Promise<{ path: string }[]> => {
	throw new Error("getSelectedFinderItems is not implemented");
};
