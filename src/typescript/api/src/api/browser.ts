/**
 * Browser extension features are not supported by this build. The namespace is kept so that
 * extensions which import it still load; `environment.canAccess(BrowserExtension)` returns false.
 */
export namespace BrowserExtension {
	export type Tab = {
		id: number;
		title?: string;
		url: string;
		active: boolean;
		browserId: string;
		/** epoch ms when the tab was last focused; 0 = unknown */
		lastAccessed: number;
		pinned: boolean;
		audible: boolean;
		focus: () => void;
		close: () => void;
	};

	const unavailable = () =>
		Promise.reject(new Error("The browser extension is not supported"));

	export async function getTabs(): Promise<Tab[]> {
		return unavailable();
	}

	export async function closeTab(
		_browserId: string,
		_tabId: number,
	): Promise<void> {
		return unavailable();
	}
}
