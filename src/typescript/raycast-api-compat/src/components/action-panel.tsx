import * as macrolight from "@macrolight/api";

// older versions of the Raycast API had ActionPanel.Item
export const ActionPanel = Object.assign(macrolight.ActionPanel, {
	Item: macrolight.Action,
});
