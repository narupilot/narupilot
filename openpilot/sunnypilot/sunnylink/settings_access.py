"""Server-side validation of SunnyLink setting definitions and values."""
import math
import operator


def setting_definitions(schema: dict) -> dict[str, tuple[dict, list[dict]]]:
  result = {}

  def rules_for(node):
    return list(node.get("visibility", [])) + list(node.get("enablement", []))

  def items(nodes, inherited):
    for item in nodes:
      rules = inherited + rules_for(item)
      if item.get("widget") in ("toggle", "option", "multiple_button") and "key" in item:
        # Duplicate definitions are ambiguous and must not be writable.
        key = item["key"]
        result[key] = (item, rules) if key not in result else ({}, [{"type": "invalid"}])
      items(item.get("sub_items", []), rules)

  def subpanels(nodes, inherited):
    for panel in nodes:
      trigger = panel.get("trigger_condition")
      if trigger is None and panel.get("trigger_key"):
        trigger = {"type": "param", "key": panel["trigger_key"], "equals": True}
      rules = inherited + rules_for(panel) + ([trigger] if trigger else [])
      items(panel.get("items", []), rules)

  for panel in schema.get("panels", []):
    if panel.get("remote_configurable") is not True:
      continue
    rules = rules_for(panel)
    items(panel.get("items", []), rules)
    subpanels(panel.get("sub_panels", []), rules)
    for section in panel.get("sections", []):
      if section.get("attestation_required"):
        continue
      section_rules = rules + rules_for(section)
      items(section.get("items", []), section_rules)
      subpanels(section.get("sub_panels", []), section_rules)
  for brand, section in schema.get("vehicle_settings", {}).items():
    if not isinstance(section, dict):
      section = {"items": section}
    if section.get("attestation_required"):
      continue
    items(section.get("items", []), [{"type": "capability", "field": "brand", "equals": brand}] + rules_for(section))
  return result


def rule_matches(rule: dict, params, capabilities: dict) -> bool:
  kind = rule["type"]
  if kind == "offroad_only":
    return params.get("IsOffroad") is True and params.get("IsEngaged") is False
  if kind == "not_engaged":
    return params.get("IsEngaged") is False and type(params.get("IsOffroad")) is bool
  if kind == "capability":
    return capabilities[rule["field"]] == rule["equals"]
  if kind == "param":
    value = params.get(rule["key"], return_default=True)
    if value is None:
      raise ValueError("unknown parameter")
    return value == rule["equals"]
  if kind == "param_compare":
    value = params.get(rule["key"], return_default=True)
    compare = {">": operator.gt, "<": operator.lt, ">=": operator.ge, "<=": operator.le}
    return compare[rule["op"]](value, rule["value"])
  if kind == "not":
    return not rule_matches(rule["condition"], params, capabilities)
  if kind in ("all", "any"):
    values = [rule_matches(r, params, capabilities) for r in rule["conditions"]]
    return all(values) if kind == "all" else any(values)
  raise ValueError("unknown setting rule")


def value_matches(item: dict, raw: bytes, params, capabilities: dict) -> bool:
  text = raw.decode("utf-8")
  widget = item["widget"]
  if widget == "toggle":
    return text in ("0", "1", "true", "false", "True", "False")
  if "options" in item:
    for option in item["options"]:
      value = option["value"]
      if isinstance(value, str):
        matches = text == value
      elif type(value) in (int, float):
        try:
          matches = math.isfinite(float(text)) and math.isclose(float(text), value, rel_tol=0, abs_tol=1e-7)
        except ValueError:
          matches = False
      else:
        matches = False
      if matches and all(rule_matches(r, params, capabilities)
                         for r in option.get("visibility", []) + option.get("enablement", [])):
        return True
    return False
  if widget == "option" and "min" in item and "max" in item:
    value = float(text)
    if not math.isfinite(value) or not item["min"] <= value <= item["max"]:
      return False
    step = item.get("step")
    if step:
      steps = (value - item["min"]) / step
      return math.isclose(steps, round(steps), rel_tol=0, abs_tol=1e-5)
    return True
  return False


def setting_allowed(definition: tuple[dict, list[dict]], raw: bytes, params, capabilities: dict) -> bool:
  item, rules = definition
  try:
    return bool(item) and all(rule_matches(rule, params, capabilities) for rule in rules) and value_matches(
      item, raw, params, capabilities)
  except (KeyError, ValueError, TypeError, OverflowError):
    return False
