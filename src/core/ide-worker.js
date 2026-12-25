import { parentPort, workerData } from 'node:worker_threads';
import { compileAndRun, runBatchTests, runStressTest } from './runner.js';
import { PACK_CHECKERS } from './pack-checkers.js';

// Existing Summit processes spawned the test worker without an operation name.
const { operation = 'test', body, stop, stream, pack } = workerData;
const cancelled = () => Atomics.load(stop, 0) !== 0;

function execute() {
  switch (operation) {
    case 'run':
      return compileAndRun(body);
    case 'stress':
      return runStressTest(body, { cancelled });
    case 'run-learn-pack': {
      const { articleId, taskId, title, tests, comparison } = pack;
      const accepts = PACK_CHECKERS[`${articleId}/${taskId}`];
      const result = runBatchTests({ ...body, tests }, { comparison, cancelled, learnPack: true, accepts });
      return { ...result, articleId, taskId, title };
    }
    case 'test': {
      const result = runBatchTests(body, {
        cancelled,
        onResult: stream ? item => parentPort.postMessage({ item }) : undefined
      });
      if (stream) delete result.results;
      return result;
    }
    default:
      throw new Error('Unknown IDE operation.');
  }
}

try {
  if (!cancelled()) parentPort.postMessage({ result: execute() });
} catch (error) {
  parentPort.postMessage({ error: error.message });
}
