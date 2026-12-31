{ Work items run on several threads: a file's zpaq blocks (pzacodec).

  ParallelFor(n, threads, job) calls job(i) once for each i in 0 .. n-1,
  on up to `threads` threads, the caller's one of them: each takes the
  next index until none is left. Which thread does which index changes
  nothing a job writes (each writes its own slot), so the outputs do not
  depend on the threads. A thread the system refuses leaves the work to
  the others. The first exception a job raises (by index) is raised again
  on the caller once every thread is done; the indexes not yet taken are
  then skipped. }
unit pzapar;

{$I pza.inc}
{$ifopt R-}{$fatal pzapar: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzapar: overflow checks ($Q+) are mandatory}{$endif}

interface

uses Classes, SysUtils, pzathread;

type
  TIndexJob = procedure(i: SizeInt) of object;

var
  { called on each thread of a ParallelFor (the caller's too) once it has
    no more work: pzaimage frees there what PJA's codec keeps in
    threadvars, which FreePascal does not free when a thread ends }
  OnWorkEnd: procedure = nil;

procedure ParallelFor(n: SizeInt; threads: Integer; job: TIndexJob);

implementation

type
  TRun = class
    n: SizeInt;
    next: LongInt;
    failed: LongInt;
    job: TIndexJob;
    errs: array of TObject;
    procedure Work;
  end;

  TRunThread = class(TJoinThread)
    run: TRun;
    procedure Execute; override;
  end;

procedure TRun.Work;
var k: LongInt;
begin
  repeat
    k := InterLockedIncrement(next) - 1;
    if (k >= n) or (failed <> 0) then Break;
    try
      job(k);
    except
      errs[k] := TObject(AcquireExceptionObject);
      InterLockedExchange(failed, 1);
    end;
  until False;
  if OnWorkEnd <> nil then OnWorkEnd;
end;

procedure TRunThread.Execute;
begin
  run.Work;
end;

procedure ParallelFor(n: SizeInt; threads: Integer; job: TIndexJob);
var r: TRun; pool: array of TRunThread; i, made: SizeInt; e: TObject;
begin
  if n <= 0 then Exit;
  if n > High(LongInt) then raise Exception.Create('ParallelFor: too many items');
  if threads > n then threads := n;
  if threads < 1 then threads := 1;
  r := TRun.Create;
  pool := nil;
  try
    r.n := n; r.next := 0; r.failed := 0; r.job := job;
    SetLength(r.errs, n);
    SetLength(pool, threads - 1);
    made := 0;
    while made < Length(pool) do begin
      try
        pool[made] := TRunThread.Create(True);
      except
        { no thread, or no memory for one: those there are do the work }
        on Exception do Break;
      end;
      pool[made].run := r;
      pool[made].Start;
      Inc(made);
    end;
    r.Work;
    for i := 0 to made - 1 do begin pool[i].Join; pool[i].Free; end;
    e := nil;
    for i := 0 to n - 1 do
      if r.errs[i] <> nil then begin
        if e = nil then e := r.errs[i] else r.errs[i].Free;
      end;
    if e <> nil then raise e;
  finally
    r.Free;
  end;
end;

end.
