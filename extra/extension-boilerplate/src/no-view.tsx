import { showToast, clearSearchBar } from "@macrolight/api";

export default async function NoView() {
	await clearSearchBar();
	await showToast({ title: "Hello from no view!" });
}
