  const query = new URLSearchParams(location.search);
  const idx = Number(query.get('module'));
  const index = Number.isInteger(idx) && idx >= 0 && idx < modules.length ? idx : 0;
  const selected = modules[index].functions.find(f => f.name === query.get('function'));
  moduleAt(index, selected ? selected.name : index === 0 ? initial : undefined);
