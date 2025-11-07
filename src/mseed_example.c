/***************************************************************************
 * A simple example demonstrating libmseed functionality
 *
 * This program demonstrates:
 * - Checking the libmseed version
 * - Creating a MS3Record structure
 * - Setting basic record parameters
 * - Encoding data into miniSEED format
 * - Writing to a file
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <libmseed.h>

int
main (int argc, char **argv)
{
  MS3Record *msr = NULL;
  int32_t *data = NULL;
  int64_t packed_samples = 0;
  int8_t verbose = 1;
  int i;

  /* Print libmseed version */
  printf ("libmseed version: %s\n\n", LIBMSEED_VERSION);

  /* Create a MS3Record structure */
  msr = msr3_init (NULL);
  if (!msr)
  {
    ms_log (2, "Error allocating MS3Record\n");
    return -1;
  }

  /* Set record parameters */
  /* Using FDSN Source ID format: FDSN:NN_SSSSS_LL_CCC for miniSEED 2 compatibility */
  strcpy (msr->sid, "FDSN:XX_TEST__B_H_Z");
  msr->reclen = 512;
  msr->pubversion = 2;
  msr->starttime = ms_timestr2nstime ("2024-01-01T00:00:00.000000Z");
  msr->samprate = 100.0;
  msr->encoding = DE_STEIM2;
  msr->numsamples = 100;
  msr->sampletype = 'i';

  /* Allocate and populate sample data */
  data = (int32_t *)malloc (msr->numsamples * sizeof (int32_t));
  if (!data)
  {
    ms_log (2, "Error allocating data array\n");
    msr3_free (&msr);
    return -1;
  }

  /* Create a simple sine wave pattern */
  for (i = 0; i < msr->numsamples; i++)
  {
    data[i] = (int32_t)(1000.0 * sin (2.0 * 3.14159265358979323846 * i / 20.0));
  }

  /* Attach data to record */
  msr->datasamples = data;

  /* Print record details */
  printf ("Record details:\n");
  printf ("  Source ID:    %s\n", msr->sid);
  printf ("  Start time:   %s\n", ms_nstime2timestr_n (msr->starttime, NULL, 0, ISOMONTHDAY_Z, NANO_MICRO_NONE));
  printf ("  Sample rate:  %.1f Hz\n", msr->samprate);
  printf ("  Samples:      %" PRId64 "\n", msr->numsamples);
  printf ("  Encoding:     %d (Steim2)\n", msr->encoding);
  printf ("  Record length: %d bytes\n\n", msr->reclen);

  /* Pack the record into miniSEED format and write to file */
  /* Use MSF_PACKVER2 flag to write miniSEED 2 format for compatibility with ObsPy */
  packed_samples = msr3_writemseed (msr, "output.mseed", 1, MSF_FLUSHDATA | MSF_PACKVER2, verbose);

  if (packed_samples < 0)
  {
    ms_log (2, "Error packing miniSEED record: %s\n", ms_errorstr (packed_samples));
  }
  else
  {
    printf ("Successfully wrote %" PRId64 " samples to output.mseed\n\n", packed_samples);
  }

  /* Now read the file back */
  MS3TraceList *mstl = NULL;
  int64_t records = 0;
  uint32_t flags = MSF_VALIDATECRC | MSF_UNPACKDATA;

  printf ("Reading back the miniSEED file...\n");

  mstl = mstl3_init (NULL);
  if (!mstl)
  {
    ms_log (2, "Error allocating MS3TraceList\n");
    msr3_free (&msr);
    return -1;
  }

  /* Read miniSEED from file */
  records = ms3_readtracelist (&mstl, "output.mseed", NULL, 0, flags, verbose);

  if (records < 0)
  {
    ms_log (2, "Error reading miniSEED file: %s\n", ms_errorstr (records));
  }
  else
  {
    printf ("Successfully read %" PRId64 " record(s) from output.mseed\n\n", records);

    /* Print trace list summary */
    mstl3_printtracelist (mstl, ISOMONTHDAY, 1, 1, 0);
  }

  /* Clean up */
  if (mstl)
    mstl3_free (&mstl, 0);

  if (msr)
    msr3_free (&msr);

  printf ("\nExample completed successfully!\n");

  return 0;
}
